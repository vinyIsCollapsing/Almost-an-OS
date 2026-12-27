#include "System.hpp"
#include "os/Shell.hpp"
#include "programs/Programs.hpp"
#include <iostream>

int main() {
    System sys;

    std::cout << "Almost-an-OS (C++ port)\n";
    std::cout << "Type 'help' for commands.\n";

    Shell shell(sys);
    shell.run();

    return 0;
}