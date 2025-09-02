#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <exception>
#include <string>

class OutOfRangeException : public std::exception {
    std::string message;
public:
    OutOfRangeException(const std::string& msg);
    const char* what() const noexcept override;
};

class IncompatibleDimException : public std::exception {
    std::string message;
public:
    IncompatibleDimException(const std::string& msg);
    const char* what() const noexcept override;
};

#endif // EXCEPTIONS_H
