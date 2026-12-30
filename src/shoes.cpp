#include "shoes.h"
#include "NgoaiLe.h"
#include <limits>

Shoes::Shoes() : Product()
{
    sizegiay = 0;
}

Shoes::Shoes(const std::string& maSP, const std::string& tenSP, const std::string& ThuongHieu, const std::string& mauSac,
             const std::string& ChatLieu, double gia, int soLuong, int sizegiay, const std::string& loaigiay)
    : Product(maSP, tenSP, ThuongHieu, mauSac, ChatLieu, gia, soLuong)
{
    if (sizegiay < 25 || sizegiay > 50)
    {
        throw LoiDuLieu("Size giay phai tu 25 den 50!");
    }
    if (loaigiay.empty())
    {
        throw LoiDuLieu("Loai giay khong duoc rong!");
    }
    this->sizegiay = sizegiay;
    this->loaigiay = loaigiay;
}

int Shoes::GetSizeGiay() const
{
    return sizegiay;
}

std::string Shoes::GetLoaiGiay() const
{
    return loaigiay;
}

void Shoes::SetSizeGiay(int sizeMoi)
{
    if (sizeMoi < 25 || sizeMoi > 50)
    {
        throw LoiDuLieu("Size giay phai tu 25 den 50!");
    }
    sizegiay = sizeMoi;
}

void Shoes::SetLoaiGiay(const std::string& loaiMoi)
{
    if (loaiMoi.empty())
    {
        throw LoiDuLieu("Loai giay khong duoc rong!");
    }
    loaigiay = loaiMoi;
}

std::string Shoes::GetTheLoai() const
{
    return "Giay";
}

void Shoes::XuatThongTin(std::ostream& out) const
{
    Product::XuatThongTin(out);
    out << "\nSize giay  : " << sizegiay;
    out << "\nLoai giay  : " << loaigiay;
}

void Shoes::NhapThongTin(std::istream& in)
{
    Product::NhapThongTin(in);

    std::cout << "Size giay (25-50): ";
    while (!(in >> sizegiay) || sizegiay < 25 || sizegiay > 50)
    {
        if (in.eof())
        {
            return;
        }
        in.clear();
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Size giay khong hop le, nhap lai (25-50): ";
    }

    std::cout << "Loai giay: ";
    in >> std::ws;
    std::getline(in, loaigiay);
}
