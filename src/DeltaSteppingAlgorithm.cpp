//
// Created by david on 03.01.2026.
//

#include "../include/DeltaSteppingAlgorithm.h"

#include <random>
#include <thread>

DeltaSteppingAlgorithm::DeltaSteppingAlgorithm(uint32_t delta, std::size_t threadCount) {
    this->delta = delta;
    this->threads = threadCount;
}

void DeltaSteppingAlgorithm::initialize(size_t nodeCount,size_t source,std::vector<std::atomic<uint64_t>>& distances,
    std::vector<size_t>& prev,std::vector<Bucket>& buckets) {

    constexpr uint64_t INF = std::numeric_limits<uint64_t>::max();
    // redefine because .resize() does not work with atomic
    distances = std::vector<std::atomic<uint64_t>>(nodeCount);
    prev.assign(nodeCount, nodeCount);

    for (size_t i = 0; i < nodeCount; ++i) {
        distances[i].store(INF);
    }

    distances[source].store(0);
    prev[source] = source;

    buckets.clear();
    buckets.resize(1);
    // add source to first bucket as its weight will always be 0
    buckets[0].push_back(source);
}

std::pair<uint64_t, std::vector<size_t>> DeltaSteppingAlgorithm::compute(const Graph& graph,size_t source,size_t destination) {
    const size_t nodeCount = graph.nodeCount();
    constexpr uint64_t INF = std::numeric_limits<uint64_t>::max();

    if (source >= nodeCount || destination >= nodeCount)
        return { INF, {} };

    if (source == destination)
        return { 0, { source } };

    std::vector<std::atomic<uint64_t>> distances;
    std::vector<size_t> prev;
    std::vector<Bucket> buckets;

    initialize(nodeCount, source, distances, prev, buckets);

    // process buckets one by one. Each is processed until empty
    for (size_t i = 0; i < buckets.size(); ++i) {
        if (!buckets[i].empty()) {
            processBucket(i, graph, distances, prev, buckets);
        }
    }

    // destination unreachable
    if (distances[destination].load() == INF)
        return { INF, {} };

    return {distances[destination].load(), reconstructPath(source, destination, prev)};
}

void DeltaSteppingAlgorithm::processBucket(const size_t bucketIndex,const Graph& graph,
    std::vector<std::atomic<uint64_t>>& distances,std::vector<size_t>& prev,std::vector<Bucket>& buckets) {

    std::vector<size_t> finalVertexBucket;

    while (!buckets[bucketIndex].empty()) {
        Bucket currentBusket;
        // transfer vertices to our bucket
        currentBusket.swap(buckets[bucketIndex]);
        finalVertexBucket.insert(finalVertexBucket.end(), currentBusket.begin(), currentBusket.end());

        // assign own vector to each thread
        std::vector<std::vector<size_t>> localInserts(threads);
        std::vector<std::thread> threadList;

        const size_t chunk = (currentBusket.size() + threads - 1) / threads;

        // assign chunks to threads
        for (size_t threadIdx = 0; threadIdx < threads; ++threadIdx) {
            size_t begin = threadIdx * chunk;
            // min to not overshoot the last chunk
            size_t end = std::min(begin + chunk, currentBusket.size());
            if (begin >= end) continue;

            threadList.emplace_back(
                &DeltaSteppingAlgorithm::lightEdgeThread,
                this,
                std::cref(graph),
                std::cref(currentBusket),
                begin,
                end,
                std::ref(distances),
                std::ref(prev),
                std::ref(localInserts[threadIdx])
            );
        }

        // wait for thread execution
        for (auto& thread : threadList) {
            thread.join();
        }

        // merge thread results back to bucket from which we started
        for (auto& destinationVertex : localInserts) {
            buckets[bucketIndex].insert(
                buckets[bucketIndex].end(),
                destinationVertex.begin(), destinationVertex.end()
            );
        }
    }

    // buckets for heavy edge threads - each gets their own
    std::vector<std::vector<size_t>> localBuckets(threads);
    std::vector<std::thread> threadList;

    const size_t chunk = (finalVertexBucket.size() + threads - 1) / threads;

    for (size_t threadIdx = 0; threadIdx < threads; ++threadIdx) {
        size_t begin = threadIdx * chunk;
        size_t end = std::min(begin + chunk, finalVertexBucket.size());
        if (begin >= end) continue;

        threadList.emplace_back(
            &DeltaSteppingAlgorithm::heavyEdgeThread,
            this,
            std::cref(graph),
            std::cref(finalVertexBucket),
            begin,
            end,
            std::ref(distances),
            std::ref(prev),
            std::ref(localBuckets),
            threadIdx
        );
    }

    for (auto& thread : threadList) thread.join();

    // put heavy vertices away to future buckets
    for (const auto& vec : localBuckets) {
        for (size_t destinationVertex : vec) {
            size_t bucketIdx = distances[destinationVertex].load() / delta;
            if (bucketIdx >= buckets.size())
                buckets.resize(bucketIdx + 1);
            buckets[bucketIdx].push_back(destinationVertex);
        }
    }
}

void DeltaSteppingAlgorithm::lightEdgeThread(
    const Graph& graph,
    const std::vector<size_t>& currentBusket,
    size_t begin,
    size_t end,
    std::vector<std::atomic<uint64_t>>& distances,
    std::vector<size_t>& prev,
    std::vector<size_t>& localInserts
) const {
    for (size_t i = begin; i < end; ++i) {
        size_t currentVertex = currentBusket[i];
        uint64_t currentDistance = distances[currentVertex].load();

        for (const auto& edge : graph.neighbours(currentVertex)) {
            // skip heavy edges
            if (edge.weight > delta) continue;

            size_t destinationVertex = edge.to;
            uint64_t newDistance = currentDistance + edge.weight;

            uint64_t old = distances[destinationVertex].load();

            // inside while in case compare_exchange_weak fails as another thread updated the atomic value
            // and old became invalid
            // based on cppreference example https://en.cppreference.com/w/cpp/atomic/atomic/compare_exchange.html
            while (newDistance < old) {
                if (distances[destinationVertex].compare_exchange_weak(old, newDistance)) {
                    prev[destinationVertex] = currentVertex;
                    localInserts.push_back(destinationVertex);
                    break;
                }
            }
        }
    }
}


void DeltaSteppingAlgorithm::heavyEdgeThread(
    const Graph& graph,
    const std::vector<size_t>& finalVertexBucket,
    size_t begin,
    size_t end,
    std::vector<std::atomic<uint64_t>>& distances,
    std::vector<size_t>& prev,
    std::vector<std::vector<size_t>>& localBuckets,
    size_t threadId
) const {
    for (size_t i = begin; i < end; ++i) {
        size_t currentVertex = finalVertexBucket[i];
        uint64_t currentDistance = distances[currentVertex].load();

        for (const auto& edge : graph.neighbours(currentVertex)) {
            // skip light edges
            if (edge.weight <= delta) continue;

            size_t destinationVertex = edge.to;
            uint64_t newDistance = currentDistance + edge.weight;

            uint64_t old = distances[destinationVertex].load();
            while (newDistance < old) {
                if (distances[destinationVertex].compare_exchange_weak(old, newDistance)) {
                    prev[destinationVertex] = currentVertex;
                    localBuckets[threadId].push_back(destinationVertex); // merged and sorted to right buckets later
                    break;
                }
            }
        }
    }
}

// return path in right order
std::vector<size_t> DeltaSteppingAlgorithm::reconstructPath( size_t source, size_t destination, const std::vector<size_t>& prev) const {
    std::vector<size_t> path;
    for (size_t destinationVertex = destination; destinationVertex != source; destinationVertex = prev[destinationVertex]) {
        path.push_back(destinationVertex);
    }
    path.push_back(source);
    std::reverse(path.begin(), path.end());
    return path;
}

std::string DeltaSteppingAlgorithm::name() const {
    return "DeltaSteppingAlgorithm";
}
