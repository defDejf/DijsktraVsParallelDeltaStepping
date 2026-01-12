//
// Created by david on 03.01.2026.
//

#ifndef ALGOCOMPARASION_GRAPHPARSER_H
#define ALGOCOMPARASION_GRAPHPARSER_H

#include <string>
#include "Graph.h"


class GraphParser {
public:
    static Graph loadFromFile(const std::string& filename);

    static Graph loadFromStdin();

    static Graph loadFromCommandLine(const std::string& input);

private:
    static Graph parseFromStream(std::istream& input);
};

#endif //ALGOCOMPARASION_GRAPHPARSER_H