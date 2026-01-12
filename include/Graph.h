//
// Created by david on 03.01.2026.
//

#ifndef ALGOCOMPARASION_GRAPH_H
#define ALGOCOMPARASION_GRAPH_H

#include <ostream>
#include <vector>


class Graph {
public:
    struct Edge {
        size_t to;
        uint32_t weight;
    };

    explicit Graph(size_t num_vertex);

    void addEdge(size_t from, size_t to, uint32_t weight);

    const std::vector<Edge>& neighbours(size_t vertexId) const;

    void saveToGraphviz(std::ostream& out) const;

    void saveToGraphvizPath(std::ostream &out, const std::vector<size_t> &path) const;

    void saveToStream(std::ostream& out) const;

    size_t nodeCount() const;

    size_t edgeCount() const;

private:
    std::vector<std::vector<Edge>> neighboursList;
    size_t numEdges;
};

#endif //ALGOCOMPARASION_GRAPH_H