//
// Created by david on 03.01.2026.
//

#include "../include/GraphParser.h"
#include "../include/Graph.h"

#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>
#include <cstdlib>

static void fail(const std::size_t line) {
    std::cerr << "Parsing failed on line " << line << "\n";
    std::exit(EXIT_FAILURE);
}

Graph GraphParser::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) {
        std::cerr << "Cannot open input file\n";
        std::exit(EXIT_FAILURE);
    }
    return parseFromStream(file);
}

Graph GraphParser::loadFromStdin() {
    return parseFromStream(std::cin);
}

Graph GraphParser::loadFromCommandLine(const std::string& input) {
    std::istringstream iss(input);
    return parseFromStream(iss);
}

Graph GraphParser::parseFromStream(std::istream& input) {
    std::size_t vertices, edges;
    std::size_t lineNumber = 1;

    if (!(input >> vertices >> edges)) {
        fail(lineNumber);
    }

    Graph graph(vertices);
    std::size_t edgeCount = 0;

    for (std::size_t i = 0; i < vertices; ++i) {
        ++lineNumber;

        std::size_t vertex;
        std::size_t neighbourCount;

        if (!(input >> vertex >> neighbourCount)) {
            fail(lineNumber);
        }

        if (vertex != i) {
            fail(lineNumber);
        }

        for (std::size_t j = 0; j < neighbourCount; ++j) {
            std::size_t to;
            uint32_t weight;

            if (!(input >> to >> weight)) {
                fail(lineNumber);
            }

            if (to >= vertices || weight == 0) {
                fail(lineNumber);
            }

            graph.addEdge(vertex, to, weight);
            ++edgeCount;
        }
    }
    
    if (edgeCount != edges) {
        std::cerr << "Error: edge count mismatch (expected " << edges << ", got " << edgeCount << ")\n";
        std::exit(EXIT_FAILURE);
    }
    
    return graph;
}
