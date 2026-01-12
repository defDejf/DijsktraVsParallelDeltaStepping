//
// Created by david on 03.01.2026.
//

#include "../include/GraphGenerator.h"

#include <set>
#include <cmath>
#include <iostream>
#include <random>

// from https://cw.fel.cvut.cz/wiki/courses/b6b36pcc/ukoly/sem_prace#obecne_pozadavky_na_semestralni_praci
double get_random_double() {
    static std::mt19937 mt{ std::random_device{}() };
    static std::uniform_real_distribution<> dist(-1000, 1000);
    return dist(mt);
}

std::size_t randomNode(const std::size_t nodeCount) {
    double r = std::fabs(get_random_double());
    return static_cast<std::size_t>(r) % nodeCount;
}

uint32_t randomWeight(const uint32_t maxWeight) {
    double r = std::fabs(get_random_double());
    return static_cast<uint32_t>(r) % maxWeight + 1;
}

Graph GraphGenerator::generateRandom(std::size_t nodeCount, std::size_t edgeCount, uint32_t maxWeight) {
    Graph graph(nodeCount);
    
    for (size_t i = 0; i < edgeCount; ++i) {
        const size_t from = randomNode(nodeCount);
        const size_t to   = randomNode(nodeCount);

        const uint32_t weight = randomWeight(maxWeight);
        graph.addEdge(from, to, weight);
    }

    // add random spanning to ensure destination is always reachable
    for (size_t i = 1; i < nodeCount; ++i) {
        const size_t parent = randomNode(i);
        graph.addEdge(parent, i, randomWeight(maxWeight));
    }

    return graph;
}
