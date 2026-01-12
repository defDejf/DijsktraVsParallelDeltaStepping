//
// Created by david on 03.01.2026.
//

#ifndef ALGOCOMPARASION_CLICONTROLLER_H
#define ALGOCOMPARASION_CLICONTROLLER_H


#include <string>
#include <cstddef>

class CLIController {
public:
    enum class InputMode {
        RANDOM,
        FILE,
        STDIN,
        COMMAND_LINE
    };

    struct Options {
        bool help = false;

        InputMode inputMode = InputMode::RANDOM;

        std::string inputFile;
        std::string graphData;
        std::string outputFile;
        std::string saveDirectory;

        std::size_t nodes = 1000;
        std::size_t edges = 5000;
        uint32_t maxWeight = 100;

        uint32_t delta = 10;
        std::size_t threads = 0;
        std::size_t source = 0;
        std::size_t destination = 0;
        bool destinationSet = false;

        std::size_t iterations = 1;

        std::size_t mode = 0;
    };

    static Options parse(int argc, char* argv[]);

    static void printHelp();

private:
    static void validate(Options& options);
};


#endif //ALGOCOMPARASION_CLICONTROLLER_H