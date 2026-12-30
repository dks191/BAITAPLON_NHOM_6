#include "accessory.h"
#include "NgoaiLe.h"

Accessory::Accessory() : Product() {}

Accessory::Accessory(const std::string& maSP, const std::string& tenSP, const std::string& ThuongHieu, const std::string& mauSac,
                     const std::string& ChatLieu, double gia, int soLuong, const std::string& loaiphukien)
    : Product(maSP, tenSP, ThuongHieu, mauSac, ChatLieu, gia, soLuong)
{
    if (loaiphukien.empty())
    {
        throw LoiDuLieu("Loai phu kien khong duoc rong!");
    }
    this->loaiphukien = loaiphukien;
}

std::string Accessory::GetLoaiPhuKien() const
{
    return loaiphukien;
}

void Accessory::SetLoaiPhuKien(const std::string& loaiMoi)
{
    if (loaiMoi.empty())
    {
        throw LoiDuLieu("Loai phu kien khong duoc rong!");
    }
    loaiphukien = loaiMoi;
}

std::string Accessory::GetTheLoai() const
{
    return "Phu Kien";
}

void Accessory::XuatThongTin(std::ostream& out) const
{
    Product::XuatThongTin(out);
    out << "\nLoai PK    : " << loaiphukien;
}

void Accessory::NhapThongTin(std::istream& in)
{
    Product::NhapThongTin(in);

    std::cout << "Loai phu kien: ";
    in >> std::ws;
    std::getline(in, loaiphukien);
}
