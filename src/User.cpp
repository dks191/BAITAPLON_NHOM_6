#include "User.h"
#include "NgoaiLe.h"

User::User() {}

User::User(const std::string& ma, const std::string& ten)
{
    this->ma = ma;
    this->ten = ten;
}

std::string User::GetMa() const
{
    return ma;
}

std::string User::GetTen() const
{
    return ten;
}

void User::SetTen(const std::string& tenMoi)
{
    if (tenMoi.empty())
    {
        throw LoiDuLieu("Ten nguoi dung khong duoc rong!");
    }
    ten = tenMoi;
}
