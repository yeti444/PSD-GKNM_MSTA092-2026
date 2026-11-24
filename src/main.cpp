#include "bench.hpp"
#include "io.hpp"
#include "multiplier.hpp"
#include "version.hpp"

#include <exception>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

void printUsage(std::ostream& out) {
    out << "Usage: matmul [--backend native|eigen] A.txt B.txt\n"
           "       matmul bench m k n\n"
           "       matmul random rows cols [seed]\n"
           "       matmul --version\n";
}

matmul::Matrix load(const std::string& path) {
    std::ifstream in(path);
    if (!in) {
        throw std::runtime_error("cannot open " + path);
    }
    return matmul::readMatrix(in);
}

unsigned long parseNumber(const std::string& s) {
    if (s.empty() || s.find_first_not_of("0123456789") != std::string::npos) {
        throw std::invalid_argument("invalid number: " + s);
    }
    return std::stoul(s);
}

std::size_t parseSize(const std::string& s) {
    const unsigned long value = parseNumber(s);
    if (value == 0) {
        throw std::invalid_argument("invalid size: " + s);
    }
    return value;
}

int run(std::vector<std::string> args) {
    if (args.size() == 4 && args[0] == "bench") {
        matmul::runBench(std::cout, parseSize(args[1]), parseSize(args[2]), parseSize(args[3]));
        return 0;
    }
    if ((args.size() == 3 || args.size() == 4) && args[0] == "random") {
        const auto seed = args.size() == 4 ? static_cast<unsigned>(parseNumber(args[3])) : 1u;
        matmul::writeMatrix(std::cout,
                            matmul::randomMatrix(parseSize(args[1]), parseSize(args[2]), seed));
        return 0;
    }

    std::string backend = "native";
    if (args.size() == 4 && args[0] == "--backend") {
        backend = args[1];
        args.erase(args.begin(), args.begin() + 2);
    }
    if (args.size() != 2) {
        printUsage(std::cerr);
        return 2;
    }
    const auto multiplier = matmul::makeMultiplier(backend);
    matmul::writeMatrix(std::cout, multiplier->multiply(load(args[0]), load(args[1])));
    return 0;
}

}

int main(int argc, char* argv[]) {
    const std::vector<std::string> args(argv + 1, argv + argc);
    if (args.size() == 1 && args[0] == "--version") {
        std::cout << "matmul " << matmul::kVersion << " (" << matmul::kGitCommit << ")\n";
        return 0;
    }
    if (args.size() == 1 && args[0] == "--help") {
        printUsage(std::cout);
        return 0;
    }

    try {
        return run(args);
    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << '\n';
        return 1;
    }
}
