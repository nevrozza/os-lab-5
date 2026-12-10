#include "commands/commands.h"
#include <exception>
#include <iostream>
#include <new>
#include <sstream>

int main() {
    try {
        std::cin.exceptions(std::ios::badbit);

        const Library library{nullptr, &SinIntegral, &translation};

        std::string line;
        while (std::getline(std::cin, line)) {
            std::istringstream input(line);
            std::string command;
            if (input >> command) execute(input, command, library);
            if (!std::cout || !std::cerr) return 1;
        }
        if (std::cin.eof() && !std::cin.bad()) return 0;
        std::cerr << "Error: input failed\n";
    } catch (const std::bad_alloc &) {
        std::cerr << "Error: out of memory\n";
    } catch (const std::ios_base::failure &) {
        std::cerr << "Error: input/output failed\n";
    } catch (const std::exception &error) {
        std::cerr << "Error: " << error.what() << '\n';
    }
    return 1;
}
