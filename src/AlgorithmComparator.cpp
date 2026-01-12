//
// Created by david on 03.01.2026.
//

#include "../include/AlgorithmComparator.h"

#include <chrono>
#include <fstream>
#include <iostream>

#include "GraphGenerator.h"
#include "GraphParser.h"

// from courseware, taken word for word
template <typename Duration>
std::chrono::milliseconds to_ms(Duration d) {
    return std::chrono::duration_cast<std::chrono::milliseconds>(d);
}

AlgorithmComparator::AlgorithmComparator(ShortestPathAlgorithm* dijkstra, ShortestPathAlgorithm* deltaStepping) {
    this->dijkstraAlg = dijkstra;
    this->deltaAlg = deltaStepping;
}

std::vector<AlgorithmComparator::Result> AlgorithmComparator::run(const CLIController::Options& options) {
    std::vector<Result> results;

    Result dijkstraRes;
    Result deltaRes;

    if (dijkstraAlg) {
        dijkstraRes.algorithmName = dijkstraAlg->name();
        dijkstraRes.averageMs = 0.0;
    }

    if (deltaAlg) {
        deltaRes.algorithmName = deltaAlg->name();
        deltaRes.averageMs = 0.0;
    }

    // no need to run multiple iterations with the same input, allow multiple just for generated
    const size_t iterations =
       options.inputMode == CLIController::InputMode::RANDOM
       ? options.iterations
       : 1;

    for (size_t i = 0; i < iterations; ++i) {
        Graph graph = loadGraph(options);
        saveGraph(graph, options.saveDirectory, i);

        if (dijkstraAlg) {
            auto res = runOnce(
                graph, *dijkstraAlg,
                options.source, options.destination
            );

            dijkstraRes.runtimesMs.push_back(res.first);
            dijkstraRes.paths.push_back(res.second);
            dijkstraRes.averageMs += res.first.count();

            // uncomment next line to view path vertices in Graphviz
            // saveGraphPath(graph, "outDij", i, res.second.second);
        }

        if (deltaAlg) {
            auto res = runOnce(
                graph, *deltaAlg,
                options.source, options.destination
            );

            deltaRes.runtimesMs.push_back(res.first);
            deltaRes.paths.push_back(res.second);
            deltaRes.averageMs += res.first.count();

            // uncomment next line to view path vertices in Graphviz
            // saveGraphPath(graph, "outDel", i, res.second.second);
        }
    }
    if (dijkstraAlg && !dijkstraRes.runtimesMs.empty()) {
        dijkstraRes.averageMs /= dijkstraRes.runtimesMs.size();
        results.push_back(dijkstraRes);
    }

    if (deltaAlg && !deltaRes.runtimesMs.empty()) {
        deltaRes.averageMs /= deltaRes.runtimesMs.size();
        results.push_back(deltaRes);
    }

    return results;
}

std::pair<std::chrono::milliseconds,std::pair<uint64_t, std::vector<size_t>>>
AlgorithmComparator::runOnce(const Graph& graph, ShortestPathAlgorithm& algorithm, size_t source, size_t destination) {
    const auto start = std::chrono::high_resolution_clock::now();
    auto res = algorithm.compute(graph, source, destination);
    const auto end = std::chrono::high_resolution_clock::now();

    return { to_ms(end - start), std::move(res) };
}

void AlgorithmComparator::saveGraph(const Graph &graph, const std::string &saveDirectory, const size_t iteration) {
    if (!saveDirectory.empty()) {
        std::string path = saveDirectory + "/graph_" + std::to_string(iteration) + ".txt";
        std::ofstream out(path.c_str());
        if (out) {
            graph.saveToStream(out);
        } else {
            std::cerr << "Failed to open output file. Make sure directory exists.\n";
        }
    }
}

void AlgorithmComparator::saveGraphPath(const Graph &graph, const std::string &saveDirectory, const size_t iteration, std::vector<size_t> nodes) {
    if (!saveDirectory.empty()) {
        std::string path = saveDirectory + "/graphviz_" + std::to_string(iteration) + ".txt";
        std::ofstream out(path.c_str());
        if (out) {
            graph.saveToGraphvizPath(out, nodes);
        } else {
            std::cerr << "Failed to open output file. Make sure directory exists.\n";
        }
    }
}

Graph AlgorithmComparator::loadGraph(const CLIController::Options& options) {
    switch (options.inputMode) {
        case CLIController::InputMode::RANDOM:

            return GraphGenerator::generateRandom(
                options.nodes,
                options.edges,
                options.maxWeight
            );

        case CLIController::InputMode::FILE:
            return GraphParser::loadFromFile(options.inputFile);

        case CLIController::InputMode::STDIN:
            return GraphParser::loadFromStdin();

        case CLIController::InputMode::COMMAND_LINE:
            return GraphParser::loadFromCommandLine(options.graphData);
    }
    return Graph(0);
}
