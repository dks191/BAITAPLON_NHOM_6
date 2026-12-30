#include "Invoice.h"
#include "NgoaiLe.h"
#include "Order.h"
#include <iomanip>

Invoice::Invoice()
{
    ma = "";
    donhang = nullptr;
    thue = 0.0;
}

Invoice::Invoice(const std::string& ma, const Order* donhang, double thue)
{
    if (thue < 0.0 || thue > 1.0)
    {
        throw LoiDuLieu("Thue VAT phai nam trong khoang 0 den 1!");
    }
    this->ma = ma;
    this->donhang = donhang;
    this->thue = thue;
}

std::string Invoice::GetMa() const
{
    return ma;
}

const Order* Invoice::GetDonHang() const
{
    return donhang;
}

double Invoice::GetThue() const
{
    return thue;
}

double Invoice::GetThanhTien() const
{
    if (donhang == nullptr)
    {
        return 0.0;
    }
    double tienHang = donhang->TinhTongTien();
    double tienThue = tienHang * thue;
    return tienHang + tienThue;
}

void Invoice::InHoaDon(std::ostream& out) const
{
    out << "============================================================\n";
    out << "                      HOA DON BAN HANG                      \n";
    out << "============================================================\n";
    out << "Ma hoa don   : " << ma << '\n';

    if (donhang == nullptr)
    {
        out << "Don hang     : (Khong co du lieu)\n";
        out << "TONG THANH TOAN: 0 VND\n";
        out << "============================================================\n";
        return;
    }

    out << "Ma don hang  : " << donhang->GetMa() << '\n';
    out << "Ma khach hang: " << donhang->GetMaKH() << '\n';
    out << "Ngay dat hang: " << donhang->GetNgay() << '\n';
    out << "------------------------------------------------------------\n";
    out << std::left
        << std::setw(5)  << "STT"
        << std::setw(24) << "Ten san pham"
        << std::setw(6)  << "SL"
        << std::setw(12) << "Don gia"
        << "Thanh tien\n";
    out << "------------------------------------------------------------\n";

    const std::vector<OrderItem>& dsChiTiet = donhang->GetDanhSachChiTiet();
    for (std::size_t i = 0; i < dsChiTiet.size(); i++)
    {
        const OrderItem& ct = dsChiTiet[i];
        out << std::left
            << std::setw(5)  << (i + 1)
            << std::setw(24) << ct.GetTenSP()
            << std::setw(6)  << ct.GetSoLuong()
            << std::setw(12) << ct.GetDonGiaMua()
            << ct.TinhThanhTien() << '\n';
    }

    double tienHang = donhang->TinhTongTien();
    double tienThue = tienHang * thue;
    double tongThanhToan = GetThanhTien();

    out << "------------------------------------------------------------\n";
    out << std::left << std::setw(22) << "Tien hang:" << tienHang << " VND\n";
    out << "Thue VAT (" << (thue * 100) << "%):       " << tienThue << " VND\n";
    out << std::left << std::setw(22) << "TONG THANH TOAN:" << tongThanhToan << " VND\n";
    out << "============================================================\n";
}
