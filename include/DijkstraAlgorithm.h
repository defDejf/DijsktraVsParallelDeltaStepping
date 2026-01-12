//
// Created by david on 03.01.2026.
//

#ifndef ALGOCOMPARASION_DIJKSTRAALGORITHM_H
#define ALGOCOMPARASION_DIJKSTRAALGORITHM_H


#include "ShortestPathAlgorithm.h"

class DijkstraAlgorithm final : public ShortestPathAlgorithm {
public:
    DijkstraAlgorithm();

    std::pair<uint64_t, std::vector<size_t>> compute(const Graph& graph, size_t source, size_t destination) override;

    std::string name() const override;
};


#endif //ALGOCOMPARASION_DIJKSTRAALGORITHM_H