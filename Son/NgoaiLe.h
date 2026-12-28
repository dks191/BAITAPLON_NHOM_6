#pragma once

#include <stdexcept>
#include <string>

class InvalidDataException : public std::runtime_error {
public:
    InvalidDataException(const std::string& message);
};

class InsufficientStockException : public std::runtime_error {
public:
    InsufficientStockException(const std::string& message);
};

class FileException : public std::runtime_error {
public:
    FileException(const std::string& message);
};
