//
// Created by david on 03.01.2026.
//

#include "../include/Graph.h"
#include <iostream>

Graph::Graph(std::size_t nodeCount) {
    neighboursList = std::vector<std::vector<Edge>>(nodeCount);
    numEdges = 0;
}

void Graph::addEdge(size_t from, size_t to, uint32_t weight) {
    neighboursList[from].push_back(Edge{ to, weight });
    ++numEdges;
}

const std::vector<Graph::Edge>& Graph::neighbours(size_t vertex) const {
    return neighboursList[vertex];
}

void Graph::saveToStream(std::ostream& out) const {
    out << nodeCount() << " " << edgeCount() << "\n";

    for (size_t vertexId = 0; vertexId < neighboursList.size(); ++vertexId) {
        const auto& edges = neighboursList[vertexId];
        out << vertexId << " " << edges.size();
        for (const auto& edge : edges) {
            out << " " << edge.to << " " << edge.weight;
        }
        out << "\n";
    }
}

void Graph::saveToGraphviz(std::ostream& out) const {
    out << "digraph {\n";

    for (std::size_t from = 0; from < neighboursList.size(); ++from) {
        for (const auto&[to, weight] : neighboursList[from]) {
            out << "  " << from << " -> " << to << " [label=" << weight << ", dir=none];\n";
        }
    }
    out << "}\n";
}

void Graph::saveToGraphvizPath(std::ostream& out, const std::vector<size_t>& path) const {
    out << "graph G {\n";
    out << "  node [shape=circle];\n";

    for (size_t u = 0; u < nodeCount(); ++u) {
        for (const auto& edge : neighbours(u)) {
            size_t v = edge.to;
            out << "  " << u << " -- " << v << " [label=\"" << edge.weight << "\"";
            out << "];\n";
        }
        // if no neighbours print vertex by itself
        if (neighbours(u).size() == 0) {
            out << "  " << u << ";\n";
        }
    }

    // highlight path vertices red
    for (size_t v : path) {
        out << "  " << v << " [style=filled, fillcolor=red];\n";
    }
    out << "}\n";
}

std::size_t Graph::nodeCount() const {
    return neighboursList.size();
}

std::size_t Graph::edgeCount() const {
    return numEdges;
}