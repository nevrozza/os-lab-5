#include "commands.h"
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>

void execute(std::istream &input, const std::string &command, const Library &library) {
    std::string extra;
    if (command == "1") {
        float a, b, e;
        if (!(input >> a >> b >> e) || (input >> extra)) {
            std::cerr << "Error: expected 1 A B e\n";
            return;
        }
        const float result = library.integral(a, b, e);
        if (!std::isfinite(result)) {
            std::cerr << "Error: invalid integral or unrepresentable step\n";
            return;
        }

        std::cout << std::setprecision(std::numeric_limits<float>::max_digits10)
                  << result << '\n' << std::flush;
        return;
    }
    if (command == "2") {
        long x;
        if (!(input >> x) || (input >> extra)) {
            std::cerr << "Error: expected 2 x\n";
            return;
        }
        std::cout << library.translate(x) << '\n' << std::flush;
        return;
    }
    std::cerr << "Error: unknown command\n";
}
