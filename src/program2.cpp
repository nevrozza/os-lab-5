#include "commands/commands.h"
#include <exception>
#include <iostream>
#include <new>
#include <sstream>

namespace {
    bool process_commands(Library &library, Library &next);
    bool switch_library(int &number, Library &library, Library &next);
}

int main() {
    Library library, next;
    bool ok = false;

    try {
        std::cin.exceptions(std::ios::badbit);
        if (load_library(1, library)) ok = process_commands(library, next);
    } catch (const std::bad_alloc &) {
        std::cerr << "Error: out of memory\n";
    } catch (const std::ios_base::failure &) {
        std::cerr << "Error: input/output failed\n";
    } catch (const std::exception &error) {
        std::cerr << "Error: " << error.what() << '\n';
    }

    // Если переключение сорвалось, оба дескриптора могут остаться открытыми.
    const bool next_closed = unload_library(next);
    const bool library_closed = unload_library(library);
    if (!ok || !next_closed || !library_closed || !std::cerr) return 1;
    return 0;
}

namespace {
    bool process_commands(Library &library, Library &next) {
        int number = 1;
        std::cerr << "Library 1 loaded\n";

        std::string line;
        while (std::getline(std::cin, line)) {
            std::istringstream input(line);
            std::string command, extra;
            if (!(input >> command)) continue;

            if (command == "0" && !(input >> extra)) {
                if (!switch_library(number, library, next)) return false;
            } else {
                execute(input, command, library);
            }
            if (!std::cout || !std::cerr) return false;
        }

        if (std::cin.eof() && !std::cin.bad()) return true;
        std::cerr << "Error: input failed\n";
        return false;
    }

    bool switch_library(int &number, Library &library, Library &next) {
        const int next_number = number == 1 ? 2 : 1;

        // Сначала загружаем новую, чтобы при ошибке осталась рабочая библиотека.
        if (!load_library(next_number, next)) return unload_library(next);
        if (!unload_library(library)) return false;
        library = next;
        next = {};

        number = next_number;
        std::cerr << "Library " << number << " loaded\n";
        return true;
    }
}
