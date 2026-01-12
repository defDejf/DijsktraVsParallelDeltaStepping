//
// Created by david on 04.01.2026.
//

#include "../include/DeltaSteppingSingleThreadAlgorithm.h"
#include <queue>
#include <random>
#include <thread>
#include <vector>


// This class was used only as a stepping stone during development. Left in to show work, however it is not intended to be used
DeltaSteppingSingleThreadAlgorithm::DeltaSteppingSingleThreadAlgorithm(uint32_t delta) {
    this->delta = delta;
}

std::pair<uint64_t, std::vector<size_t>> DeltaSteppingSingleThreadAlgorithm::compute(const Graph &graph, size_t source,
                                                                                     size_t destination) {
    const size_t nodeCount = graph.nodeCount();
    constexpr uint64_t INF = std::numeric_limits<uint64_t>::max();

    if (source >= nodeCount || destination >= nodeCount) {
        return { INF, {} };
    }

    if (source == destination) {
        return { 0, { source } };
    }

    std::vector<uint64_t> dist;
    std::vector<size_t> prev;
    std::vector<Bucket> buckets;

    initialize(nodeCount, source, dist, prev, buckets);

    for (size_t i = 0; i < buckets.size(); ++i) {
        if (!buckets[i].empty()) {
            processBucket(i, graph, dist, prev, buckets);
        }
    }

    if (dist[destination] == INF) {
        return { INF, {} };
    }

    return {dist[destination],reconstructPath(source, destination, prev)};
}


void DeltaSteppingSingleThreadAlgorithm::processBucket(
    size_t bucketIndex,
    const Graph& graph,
    std::vector<uint64_t>& dist,
    std::vector<size_t>& prev,
    std::vector<Bucket>& buckets
) {
    std::vector<size_t> finalBucketVertices;
    relaxLightEdges(bucketIndex,graph,dist,prev,buckets,finalBucketVertices);
    relaxHeavyEdges(graph,dist,prev,buckets,finalBucketVertices);
}

void DeltaSteppingSingleThreadAlgorithm::initialize(
    size_t nodeCount,
    size_t source,
    std::vector<uint64_t>& dist,
    std::vector<size_t>& prev,
    std::vector<Bucket>& buckets
) {
    constexpr uint64_t INF = std::numeric_limits<uint64_t>::max();

    dist.assign(nodeCount, INF);
    prev.assign(nodeCount, nodeCount);

    dist[source] = 0;
    prev[source] = source;

    buckets.clear();
    buckets.resize(1);
    buckets[0].push_back(source);
}

void DeltaSteppingSingleThreadAlgorithm::relaxLightEdges(
    size_t bucketIndex,
    const Graph& graph,
    std::vector<uint64_t>& dist,
    std::vector<size_t>& prev,
    std::vector<Bucket>& buckets,
    std::vector<size_t>& finalBucketVertices
) const {
    while (!buckets[bucketIndex].empty()) {
        Bucket bucketToProcess;
        bucketToProcess.swap(buckets[bucketIndex]);
        finalBucketVertices.insert(finalBucketVertices.end(), bucketToProcess.begin(), bucketToProcess.end());

        for (size_t u : bucketToProcess) {
            for (const auto& edge : graph.neighbours(u)) {
                if (edge.weight > delta)
                    continue;

                size_t currentVertex = edge.to;
                uint64_t newDistance = dist[u] + edge.weight;

                if (newDistance < dist[currentVertex]) {
                    dist[currentVertex] = newDistance;
                    prev[currentVertex] = u;

                    size_t bi = newDistance / delta;
                    if (bi >= buckets.size())
                        buckets.resize(bi + 1);

                    buckets[bucketIndex].push_back(currentVertex);
                }
            }
        }
    }
}

void DeltaSteppingSingleThreadAlgorithm::relaxHeavyEdges(const Graph &graph, std::vector<uint64_t> &dist,
    std::vector<size_t> &prev, std::vector<Bucket> &buckets, const std::vector<size_t> &finalBucketVertices) const {
    for (size_t u : finalBucketVertices) {
        for (const auto& edge : graph.neighbours(u)) {
            if (edge.weight <= delta)
                continue;

            size_t currentVertex = edge.to;
            uint64_t newDistance = dist[u] + edge.weight;

            if (newDistance < dist[currentVertex]) {
                dist[currentVertex] = newDistance;
                prev[currentVertex] = u;

                size_t bi = newDistance / delta;
                if (bi >= buckets.size()) {
                    buckets.resize(bi + 1);
                }

                buckets[bi].push_back(currentVertex);
            }
        }
    }
}

std::vector<size_t> DeltaSteppingSingleThreadAlgorithm::reconstructPath(size_t source, size_t destination, const std::vector<size_t>& prev) const {
    std::vector<size_t> path;

    for (size_t currentVertex = destination; currentVertex != source; currentVertex = prev[currentVertex]) {
        path.push_back(currentVertex);
    }

    path.push_back(source);
    std::reverse(path.begin(), path.end());
    return path;
}

std::string DeltaSteppingSingleThreadAlgorithm::name() const {
    return "DeltaSteppingSingleThreadAlgorithm";
}
