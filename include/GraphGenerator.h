//
// Created by david on 03.01.2026.
//

#ifndef ALGOCOMPARASION_GRAPHGENERATOR_H
#define ALGOCOMPARASION_GRAPHGENERATOR_H


#ifndef GRAPH_GENERATOR_H
#define GRAPH_GENERATOR_H

#include "Graph.h"
#include <cstddef>

class GraphGenerator {
public:
    static Graph generateRandom(std::size_t nodeCount, std::size_t edgeCount, uint32_t maxWeight);
};

#endif
#endif //ALGOCOMPARASION_GRAPHGENERATOR_H