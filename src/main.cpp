#include "io.hpp"
#include "multiply.hpp"
#include "version.hpp"

#include <exception>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {

void printUsage(std::ostream& out) {
    out << "Usage: matmul A.txt B.txt\n"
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
    const std::string first = argc > 1 ? argv[1] : "";
    if (argc == 2 && first == "--version") {
        std::cout << "matmul " << matmul::kVersion << " (" << matmul::kGitCommit << ")\n";
        return 0;
    }
    if (argc == 2 && first == "--help") {
        printUsage(std::cout);
        return 0;
    }
    if (argc != 3) {
        printUsage(std::cerr);
        return 2;
    }

    try {
        matmul::writeMatrix(std::cout, matmul::multiply(load(argv[1]), load(argv[2])));
    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
