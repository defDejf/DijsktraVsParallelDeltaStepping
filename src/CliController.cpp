//
// Created by david on 03.01.2026.
//

#include "../include/CliController.h"


#include <iostream>
#include <cstdlib>
#include <cstring>
#include <sstream>
#include <thread>

CLIController::Options CLIController::parse(int argc, char* argv[]) {
    Options options;

    std::ostringstream oss;
    for (int i = 1; i < argc; ++i) {
        oss << argv[i] << " ";
    }
    std::istringstream iss(oss.str());

    std::string token;
    while (iss >> token) {

        if (token == "--help") {
            options.help = true;
            return options;
        }
        else if (token == "--input") {
            std::string value;
            if (!(iss >> value)) {
                std::cerr << "Error: --input requires a value\n";
                std::exit(EXIT_FAILURE);
            }

            if (value == "stdin") {
                options.inputMode = InputMode::STDIN;
            }
            else {
                options.inputMode = InputMode::FILE;
                options.inputFile = value;
            }
        }
        else if (token == "--graph") {
            if (!(iss >> options.graphData)) {
                std::cerr << "Error: --graph requires a value\n";
                std::exit(EXIT_FAILURE);
            }
            options.inputMode = InputMode::COMMAND_LINE;
        }
        else if (token == "--output") {
            if (!(iss >> options.outputFile)) {
                std::cerr << "Error: --output requires a value\n";
                std::exit(EXIT_FAILURE);
            }
        }
        else if (token == "--save") {
            if (!(iss >> options.saveDirectory)) {
                std::cerr << "Error: --save requires a directory\n";
                std::exit(EXIT_FAILURE);
            }
        }
        else if (token == "--nodes") {
            if (!(iss >> options.nodes)) {
                std::cerr << "Error: --nodes requires an integer value\n";
                std::exit(EXIT_FAILURE);
            }
        }
        else if (token == "--edges") {
            if (!(iss >> options.edges)) {
                std::cerr << "Error: --edges requires an integer value\n";
                std::exit(EXIT_FAILURE);
            }
        }
        else if (token == "--weight") {
            if (!(iss >> options.maxWeight)) {
                std::cerr << "Error: --weight requires an integer value\n";
                std::exit(EXIT_FAILURE);
            }
        }
        else if (token == "--delta") {
            if (!(iss >> options.delta)) {
                std::cerr << "Error: --delta requires an integer value\n";
                std::exit(EXIT_FAILURE);
            }
        }
        else if (token == "--threads") {
            if (!(iss >> options.threads)) {
                std::cerr << "Error: --threads requires an integer value\n";
                std::exit(EXIT_FAILURE);
            }
        }
        else if (token == "--source") {
            if (!(iss >> options.source)) {
                std::cerr << "Error: --source requires an integer value\n";
                std::exit(EXIT_FAILURE);
            }
        }
        else if (token == "--destination") {
            if (!(iss >> options.destination)) {
                std::cerr << "Error: --destination requires an integer value\n";
                std::exit(EXIT_FAILURE);
            }
            options.destinationSet = true;
        }
        else if (token == "--iterations") {
            if (!(iss >> options.iterations)) {
                std::cerr << "Error: --iterations requires an integer value\n";
                std::exit(EXIT_FAILURE);
            }
        }
        else if (token == "--mode") {
            if (!(iss >> options.mode)) {
                std::cerr << "Error: --mode requires an integer value\n";
                std::exit(EXIT_FAILURE);
            }
        }
        else {
            std::cerr << "Error: Unknown option '" << token << "'\n";
            std::exit(EXIT_FAILURE);
        }
    }

    validate(options);
    return options;
}

void CLIController::validate(Options& options) {
    constexpr std::size_t MAX_NODES = 2000000;
    constexpr std::size_t MAX_EDGES = 10000000;
    constexpr std::size_t MAX_WEIGHT = 1000000;
    constexpr std::size_t MAX_DELTA = 10000;
    constexpr std::size_t MAX_THREADS = 64;
    constexpr std::size_t MAX_ITERATIONS = 100;
    constexpr std::size_t MODES = 2;

    if (options.nodes == 0 || options.nodes > MAX_NODES) {
        std::cerr << "Error: --nodes must be in range 1.." << MAX_NODES << "\n";
        std::exit(EXIT_FAILURE);
    }

    if (options.edges == 0 || options.edges > MAX_EDGES) {
        std::cerr << "Error: --edges must be in range 1.." << MAX_EDGES << "\n";
        std::exit(EXIT_FAILURE);
    }

    // if (options.edges < options.nodes - 1) {
    //     std::cerr << "Error: --edges must be >= nodes - 1\n";
    //     std::exit(EXIT_FAILURE);
    // }

    // if (options.edges > options.nodes * (options.nodes - 1)) {
    //     std::cerr << "Warning: exceeded maximum possible number of edges for this number of nodes.\n"
    //                  "Lowering the number to: nodes * (nodes-1).\n";
    //     options.edges = options.nodes * (options.nodes - 1);
    // }

    if (options.maxWeight == 0 || options.maxWeight > MAX_WEIGHT) {
        std::cerr << "Error: --weight must be in range 1.." << MAX_WEIGHT << "\n";
        std::exit(EXIT_FAILURE);
    }

    if (options.delta == 0 || options.delta > MAX_DELTA) {
        std::cerr << "Error: --delta must be in range 1.." << MAX_DELTA << "\n";
        std::exit(EXIT_FAILURE);
    }

    if (options.iterations == 0 || options.iterations > MAX_ITERATIONS) {
        std::cerr << "Error: --iterations must be in range 1.." << MAX_ITERATIONS << "\n";
        std::exit(EXIT_FAILURE);
    }

    if (!options.inputFile.empty() && options.iterations > 1) {
        std::cerr << "Error: --iterations > 1 is not allowed with --input\n";
        std::exit(EXIT_FAILURE);
    }

    if (options.source >= options.nodes) {
        std::cerr << "Error: --source must be < " << options.nodes << " (number of nodes)\n";
        std::exit(EXIT_FAILURE);
    }

    if (options.destination >= options.nodes) {
        std::cerr << "Error: --destination must be < " << options.nodes << " (number of nodes)\n";
        std::exit(EXIT_FAILURE);
    }

    if (!options.destinationSet && options.inputMode != InputMode::RANDOM) {
        std::cerr << "Error: --destination must be set manually when not using random graphs.\n";
        std::exit(EXIT_FAILURE);
    }

    if (!options.destinationSet) {
        options.destination = options.nodes - 1;
    }

    if (options.mode > MODES) {
        std::cerr << "Error: --mode must be range 0.." << MODES << "\n";
        std::exit(EXIT_FAILURE);
    }

    if (options.threads == 0) {
        options.threads = std::thread::hardware_concurrency();
        if (options.threads == 0) {
            options.threads = 1;
        }
    }

    if (options.threads > MAX_THREADS) {
        std::cerr << "Error: --threads must be <= " << MAX_THREADS << "\n";
        std::exit(EXIT_FAILURE);
    }
}

// this was generated mostly by chatGPT, I will not write this wall of text by hand
void CLIController::printHelp() {
    std::cout <<
        "Default behavior:\n"
        "  Run comparison of Dijkstra and Delta-Stepping\n"
        "  on a randomly generated graph.\n\n"

        "Input options (exactly one may be used):\n"
        "  (no input option)      Generate a random graph (default)\n"
        "  --input <file>         Load graph from file\n"
        "  --input stdin          Read graph from standard input\n"
        "  --graph <string>       Read graph from command line\n\n"

        "Output options:\n"
        "  --output <file>        Write results to file (default: stdout)\n"
        "  --save <dir>           Save generated graphs in input format\n\n"

        "Random graph generation:\n"
        "  --nodes <n>            Number of vertices (default: 1000, max: 2 000 000)\n"
        "  --edges <m>            Number of random edges on top of spanning tree (default: 5000, max: 10 000 000)\n"
        "  --weight <w>           Maximum edge weight (default: 100, max: 1 000 000)\n\n"

        "Algorithm parameters:\n"
        "  --delta <d>            Delta value for delta-stepping (default: 10, min: 1, max: 10 000)\n"
        "  --threads <t>          Number of threads (default: auto, max: 64)\n"
        "  --source <v>           Source vertex (default: 0)\n"
        "  --destination <v>      Destination vertex (if not selected, last num_nodes-1 is used). Mandatory for non-random input.\n\n"

        "Benchmarking:\n"
        "  --mode <m>             Select mode m: 0 (default) - both algorithms, 1 - Dijkstra only, 2 - parallel DeltaStepping only \n"
        "  --iterations <k>       Run comparison k times on random graphs (default: 1, max: 1000)\n\n";
}
