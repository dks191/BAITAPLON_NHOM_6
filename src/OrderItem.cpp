#include "OrderItem.h"
#include "NgoaiLe.h"

OrderItem::OrderItem(const std::string& maSP, const std::string& tenSP, int soLuong, double donGiaMua)
                     {
    if (soLuong <= 0)
    {
        throw LoiDuLieu("So luong mua phai lon hon 0!");
    }
    if (donGiaMua < 0)
    {
        throw LoiDuLieu("Don gia khong duoc am!");
    }

    this->maSP = maSP;
    this->tenSP = tenSP;
    this->soLuong = soLuong;
    this->donGiaMua = donGiaMua;
}

std::string OrderItem::GetMaSP() const
{
    return maSP;
}

std::string OrderItem::GetTenSP() const
{
    return tenSP;
}

int OrderItem::GetSoLuong() const
{
    return soLuong;
}

double OrderItem::GetDonGiaMua() const
{
    return donGiaMua;
}

double OrderItem::TinhThanhTien() const
{
    return soLuong * donGiaMua;
}

std::ostream& operator<<(std::ostream& out, const OrderItem& ct)
{
    out << ct.maSP << " (" << ct.tenSP << ")"
        << " | SL: " << ct.soLuong
        << " | Don gia: " << ct.donGiaMua
        << " | Thanh tien: " << ct.TinhThanhTien();
    return out;
}
