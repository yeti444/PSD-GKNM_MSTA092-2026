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
           "       matmul --version\n";
}

matmul::Matrix load(const std::string& path) {
    std::ifstream in(path);
    if (!in) {
        throw std::runtime_error("cannot open " + path);
    }
    return matmul::readMatrix(in);
}

}

int main(int argc, char* argv[]) {
    std::vector<std::string> args(argv + 1, argv + argc);
    if (args.size() == 1 && args[0] == "--version") {
        std::cout << "matmul " << matmul::kVersion << " (" << matmul::kGitCommit << ")\n";
        return 0;
    }
    if (args.size() == 1 && args[0] == "--help") {
        printUsage(std::cout);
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

    try {
        const auto multiplier = matmul::makeMultiplier(backend);
        matmul::writeMatrix(std::cout, multiplier->multiply(load(args[0]), load(args[1])));
    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
