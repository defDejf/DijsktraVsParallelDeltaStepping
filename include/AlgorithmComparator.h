//
// Created by david on 03.01.2026.
//

#ifndef ALGOCOMPARASION_ALGORTIHMCOMPARATOR_H
#define ALGOCOMPARASION_ALGORTIHMCOMPARATOR_H

#include <chrono>
#include <string>
#include <vector>

#include "CliController.h"
#include "ShortestPathAlgorithm.h"


class AlgorithmComparator {
public:
    struct Result {
        std::string algorithmName;
        std::vector<std::pair<uint64_t, std::vector<size_t>>> paths;
        std::vector<std::chrono::milliseconds> runtimesMs;
        double averageMs;
    };

    AlgorithmComparator(ShortestPathAlgorithm* dijkstra,ShortestPathAlgorithm* deltaStepping);

    std::pair<std::chrono::milliseconds,std::pair<uint64_t, std::vector<size_t>>>
    runOnce(const Graph& graph, ShortestPathAlgorithm& algorithm, size_t source, size_t destination);

    void saveGraph(const Graph &graph, const std::string &saveDirectory, size_t iteration);

    void saveGraphPath(const Graph &graph, const std::string &saveDirectory, size_t iteration, std::vector<size_t> path);

    Graph loadGraph(const CLIController::Options& options);

    std::vector<Result> run(const CLIController::Options& options);

private:
    ShortestPathAlgorithm* dijkstraAlg;
    ShortestPathAlgorithm* deltaAlg;
};



#endif //ALGOCOMPARASION_ALGORTIHMCOMPARATOR_H