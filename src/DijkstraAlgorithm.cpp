//
// Created by david on 03.01.2026.
//

#include "../include/DijkstraAlgorithm.h"

#include <queue>
#include <random>
#include <thread>
#include <vector>

DijkstraAlgorithm::DijkstraAlgorithm() = default;

std::pair<uint64_t, std::vector<size_t>> DijkstraAlgorithm::compute(const Graph &graph, size_t source, size_t destination) {
    const size_t n = graph.nodeCount();
    constexpr uint64_t INF = std::numeric_limits<uint64_t>::max();

    if (source >= n || destination >= n) {
        return { INF, {} };
    }

    if (source == destination) {
        return { 0, { source } };
    }

    std::vector dist(n, INF);
    std::vector prev(n, n);

    std::priority_queue<std::pair<uint64_t, size_t>,
                        std::vector<std::pair<uint64_t, size_t>>,
                        std::greater<>
    > queue;

    dist[source] = 0;
    prev[source] = source;
    queue.emplace(0, source);

    while (!queue.empty()) {
        auto [currentDistance, currentVertex] = queue.top();
        queue.pop();

        if (currentDistance > dist[currentVertex]) {
            continue;
        }

        if (currentVertex == destination) {
            break;
        }

        for (const auto& edge : graph.neighbours(currentVertex)) {
            const size_t neighbourVertex = edge.to;
            const uint64_t edgeWeight = edge.weight;

            // update best distances
            if (dist[currentVertex] + edgeWeight < dist[neighbourVertex]) {
                dist[neighbourVertex] = dist[currentVertex] + edgeWeight;
                prev[neighbourVertex] = currentVertex;
                queue.emplace(dist[neighbourVertex], neighbourVertex);
            }
        }
    }

    // destination unreachable
    if (dist[destination] == INF) {
        return { INF, {} };
    }
    
    std::vector<size_t> path;
    for (size_t pathVertex = destination; pathVertex != source; pathVertex = prev[pathVertex]) {
        path.push_back(pathVertex);
    }
    path.push_back(source);
    std::reverse(path.begin(), path.end());

    return { dist[destination], path };
}

std::string DijkstraAlgorithm::name() const {
    return "DijkstraAlgorithm";
}
