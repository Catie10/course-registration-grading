#ifndef INPUTHELPER_H
#define INPUTHELPER_H
#include <string>

class InputHelper {
public:
    static int readInt(const std::string& prompt);
    static double readDouble(const std::string& prompt);
    static std::string readLine(const std::string& prompt);
};

#endif
