#include "clothes.h"
#include "NgoaiLe.h"

Clothes::Clothes() : Product() {}

Clothes::Clothes(const std::string& maSP, const std::string& tenSP, const std::string& ThuongHieu, const std::string& mauSac,
                 const std::string& ChatLieu, double gia, int soLuong, const std::string& kieudang, const std::string& gioitinh)
    : Product(maSP, tenSP, ThuongHieu, mauSac, ChatLieu, gia, soLuong)
{
    if (kieudang.empty() || gioitinh.empty())
    {
        throw LoiDuLieu("Kieu dang va gioi tinh khong duoc rong!");
    }
    this->kieudang = kieudang;
    this->gioitinh = gioitinh;
}

std::string Clothes::GetKieuDang() const
{
    return kieudang;
}

std::string Clothes::GetGioiTinh() const
{
    return gioitinh;
}

void Clothes::SetKieuDang(const std::string& kieuDangMoi)
{
    if (kieuDangMoi.empty())
    {
        throw LoiDuLieu("Kieu dang khong duoc rong!");
    }
    kieudang = kieuDangMoi;
}

void Clothes::SetGioiTinh(const std::string& gioiTinhMoi)
{
    if (gioiTinhMoi.empty())
    {
        throw LoiDuLieu("Gioi tinh khong duoc rong!");
    }
    gioitinh = gioiTinhMoi;
}

std::string Clothes::GetTheLoai() const
{
    return "Quan ao";
}

void Clothes::XuatThongTin(std::ostream& out) const
{
    Product::XuatThongTin(out);
    out << "\nKieu dang  : " << kieudang;
    out << "\nGioi tinh  : " << gioitinh;
}

void Clothes::NhapThongTin(std::istream& in)
{
    Product::NhapThongTin(in);

    std::cout << "Kieu dang: ";
    in >> std::ws;
    std::getline(in, kieudang);

    std::cout << "Gioi tinh: ";
    in >> std::ws;
    std::getline(in, gioitinh);
}
