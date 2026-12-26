// Author: Hatice Tugba Bayraktar
// Date: 25.12.2026
#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H
#include <stdexcept>
#include <string>

class SystemException : public std::runtime_error {
public:
    explicit SystemException(const std::string& msg);
};

class NotFoundException : public SystemException { public: using SystemException::SystemException; };
class AuthenticationException : public SystemException { public: using SystemException::SystemException; };
class CapacityException : public SystemException { public: using SystemException::SystemException; };
class DuplicateEnrollmentException : public SystemException { public: using SystemException::SystemException; };
class CreditLimitException : public SystemException { public: using SystemException::SystemException; };
class InvalidStateException : public SystemException { public: using SystemException::SystemException; };
class WeightException : public SystemException { public: using SystemException::SystemException; };
class InvalidScoreException : public SystemException { public: using SystemException::SystemException; };

#endif
