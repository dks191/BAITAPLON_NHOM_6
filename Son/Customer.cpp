#include "Customer.h"

Customer::Customer(const std::string& ma, const std::string& ten, const std::string& sdt, const std::string& diachi)
{
    this->ma = std::move(ma);
    this->ten = std::move(ten);
    if(sdt.size() > 10)
    {
        throw std::invalid_argument("So dien thoai khong hop le");
    }
    else 
    this->sdt = std::move(sdt);
    this->diachi = std::move(diachi);
}