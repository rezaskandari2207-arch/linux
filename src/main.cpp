#include "Shell.hpp"
#include <iostream>

int main() {
    sim::Shell shell;
    shell.run(std::cin, std::cout, std::cerr);
}
