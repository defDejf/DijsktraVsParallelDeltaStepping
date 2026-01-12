//
// Created by david on 03.01.2026.
//

#ifndef ALGOCOMPARASION_SHORTESTPATHALGORITHM_H
#define ALGOCOMPARASION_SHORTESTPATHALGORITHM_H


#ifndef SHORTEST_PATH_ALGORITHM_H
#define SHORTEST_PATH_ALGORITHM_H

#include <vector>
#include <string>
#include "Graph.h"

// interface to make extension of compared algorithms simple
class ShortestPathAlgorithm {
public:
    virtual ~ShortestPathAlgorithm() = default;

    virtual std::pair<uint64_t, std::vector<size_t>> compute(const Graph& graph, size_t source, size_t destination) = 0;

    virtual std::string name() const = 0;
};

#endif //SHORTEST_PATH_ALGORITHM_H
#endif //ALGOCOMPARASION_SHORTESTPATHALGORITHM_H