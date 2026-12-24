#include "Exceptions.h"

SystemException::SystemException(const std::string& msg) : std::runtime_error(msg) {}
