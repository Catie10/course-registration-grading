// Author: Hatice Tugba Bayraktar
// Date: 25.12.2026
#include "InputHelper.h"
#include <iostream>
#include <limits>
#include <cstdlib>

namespace {
    void clearLine() {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    void checkEof() {
        if (std::cin.eof()) {
            std::cout << "\nInput closed. Exiting.\n";
            std::exit(0);
        }
    }
}

int InputHelper::readInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            clearLine();
            return value;
        }
        checkEof();
        std::cin.clear();
        clearLine();
        std::cout << "Please enter a whole number.\n";
    }
}

double InputHelper::readDouble(const std::string& prompt) {
    double value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            clearLine();
            return value;
        }
        checkEof();
        std::cin.clear();
        clearLine();
        std::cout << "Please enter a number.\n";
    }
}

std::string InputHelper::readLine(const std::string& prompt) {
    std::string line;
    std::cout << prompt;
    std::getline(std::cin, line);
    checkEof();
    return line;
}
