#include <cstring>
#include <iostream>

#include "version.hpp"

namespace {

void printUsage(std::ostream& out) {
    out << "Usage: matmul [--help] [--version]\n";
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc == 2 && std::strcmp(argv[1], "--version") == 0) {
        std::cout << "matmul " << matmul::kVersion << " (" << matmul::kGitCommit << ")\n";
        return 0;
    }
    if (argc == 2 && std::strcmp(argv[1], "--help") == 0) {
        printUsage(std::cout);
        return 0;
    }
    printUsage(std::cerr);
    return 2;
}
