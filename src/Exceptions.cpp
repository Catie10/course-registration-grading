// Author: Hatice Tugba Bayraktar
// Date: 25.12.2026
#include "Exceptions.h"

SystemException::SystemException(const std::string& msg) : std::runtime_error(msg) {}
