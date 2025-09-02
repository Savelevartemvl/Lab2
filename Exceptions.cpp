#include "Exceptions.h"

OutOfRangeException::OutOfRangeException(const std::string& msg) 
    : message("[OutOfRange] " + msg) {}

const char* OutOfRangeException::what() const noexcept {
    return message.c_str();
}

IncompatibleDimException::IncompatibleDimException(const std::string& msg) 
    : message("[IncompatibleDim] " + msg) {}

const char* IncompatibleDimException::what() const noexcept {
    return message.c_str();
}
