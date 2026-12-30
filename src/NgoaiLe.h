#pragma once

#include <stdexcept>
#include <string>

class LoiDuLieu : public std::runtime_error
{
public:
    LoiDuLieu(const std::string& message);
};

class LoiTonKho : public std::runtime_error
{
public:
    LoiTonKho(const std::string& message);
};

class LoiFile : public std::runtime_error
{
public:
    LoiFile(const std::string& message);
};
