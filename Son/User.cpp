#include "User.h"

User::User(const std::string& ma, const std::string& ten)
{
    this->ma = std::move(ma);
    this->ten = std::move(ten);
}

std::string User::GetMa() const
{
    return ma;
}

std::string User::GetTen() const
{
    return ten;
}

void User::SetTen(const std::string& ten)
{
    this->ten = ten;
}

