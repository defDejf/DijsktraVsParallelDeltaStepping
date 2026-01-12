//
// Created by david on 04.01.2026.
//

#ifndef ALGOCOMPARASION_DELTASTEPPINGSINGLETHREADALGORITHM_H
#define ALGOCOMPARASION_DELTASTEPPINGSINGLETHREADALGORITHM_H
#include <string>
#include <vector>

#include "Graph.h"
#include "ShortestPathAlgorithm.h"


class DeltaSteppingSingleThreadAlgorithm final : public ShortestPathAlgorithm {
public:
    explicit DeltaSteppingSingleThreadAlgorithm(
        uint32_t delta
    );

    std::pair<uint64_t, std::vector<size_t>> compute(const Graph& graph, size_t source, size_t destination) override;

    std::string name() const override;

private:
    using Bucket = std::vector<size_t>;

    void initialize(
        size_t n,
        size_t source,
        std::vector<uint64_t>& dist,
        std::vector<size_t>& prev,
        std::vector<Bucket>& buckets
    );

    void processBucket(
        size_t bucketIndex,
        const Graph& graph,
        std::vector<uint64_t>& dist,
        std::vector<size_t>& prev,
        std::vector<Bucket>& buckets
    );

    void relaxLightEdges(
        size_t bucketIndex,
        const Graph& graph,
        std::vector<uint64_t>& dist,
        std::vector<size_t>& prev,
        std::vector<Bucket>& buckets,
        std::vector<size_t>& R
    ) const;

    void relaxHeavyEdges(
        const Graph& graph,
        std::vector<uint64_t>& dist,
        std::vector<size_t>& prev,
        std::vector<Bucket>& buckets,
        const std::vector<size_t>& R
    ) const;

    std::vector<size_t> reconstructPath(size_t source, size_t destination, const std::vector<size_t>& prev) const;

    uint32_t delta;
};


#endif //ALGOCOMPARASION_DELTASTEPPINGSINGLETHREADALGORITHM_H