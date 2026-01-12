//
// Created by david on 03.01.2026.
//

#ifndef ALGOCOMPARASION_DELTASTEPPINGALGIRITHM_H
#define ALGOCOMPARASION_DELTASTEPPINGALGIRITHM_H

#include <atomic>
#include <string>

#include "Graph.h"
#include "ShortestPathAlgorithm.h"


class DeltaSteppingAlgorithm final : public ShortestPathAlgorithm {
public:
    DeltaSteppingAlgorithm(
        uint32_t delta,
        std::size_t threadCount
    );

    std::pair<uint64_t, std::vector<size_t>> compute(const Graph& graph, size_t source, size_t destination) override;

    std::string name() const override;

private:
    uint32_t delta;
    std::size_t threads;

    using Bucket = std::vector<size_t>;

    void initialize(
        size_t n,
        size_t source,
        std::vector<std::atomic<uint64_t>>& dist,
        std::vector<size_t>& prev,
        std::vector<Bucket>& buckets
    );

    void processBucket(
        size_t bucketIndex,
        const Graph& graph,
        std::vector<std::atomic<uint64_t>>& dist,
        std::vector<size_t>& prev,
        std::vector<Bucket>& buckets
    );

    void lightEdgeThread(
        const Graph& graph,
        const std::vector<size_t>& S,
        size_t begin,
        size_t end,
        std::vector<std::atomic<uint64_t>>& dist,
        std::vector<size_t>& prev,
        std::vector<size_t>& localInserts
    ) const;

    void heavyEdgeThread(
        const Graph &graph,
        const std::vector<size_t> &finalVertexBucket,
        size_t begin,
        size_t end,
        std::vector<std::atomic<uint64_t>> &distances,
        std::vector<size_t> &prev,
        std::vector<std::vector<size_t>> &localBuckets, size_t threadId
    ) const;

    std::vector<size_t> reconstructPath(size_t source,size_t destination, const std::vector<size_t>& prev) const;
};

#endif //ALGOCOMPARASION_DELTASTEPPINGALGIRITHM_H