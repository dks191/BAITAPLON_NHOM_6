#include "NgoaiLe.h"

LoiDuLieu::LoiDuLieu(const std::string& message) : std::runtime_error(message) {}

LoiTonKho::LoiTonKho(const std::string& message) : std::runtime_error(message) {}

LoiFile::LoiFile(const std::string& message) : std::runtime_error(message) {}
