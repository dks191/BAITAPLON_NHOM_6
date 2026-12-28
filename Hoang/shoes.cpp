#include "shoes.h"
#include <iostream>
#include <limits>

Shoes::Shoes() : Product(), sizegiay(0) {}

Shoes::Shoes(const std::string& maSP, const std::string& tenSP,
             const std::string& ThuongHieu, const std::string& mauSac,
             const std::string& ChatLieu, double gia, int soLuong,
             int sizegiay, const std::string& loaigiay)
    : Product(maSP, tenSP, ThuongHieu, mauSac, ChatLieu, gia, soLuong),
      sizegiay(sizegiay), loaigiay(loaigiay) {}

Shoes::~Shoes() {}

int Shoes::GetSizeGiay() const { return sizegiay; }
std::string Shoes::GetLoaiGiay() const { return loaigiay; }
std::string Shoes::GetSize() const { return std::to_string(sizegiay); }

void Shoes::SetSizeGiay(int sizegiay) {
    if (sizegiay > 0) this->sizegiay = sizegiay;
}

void Shoes::SetLoaiGiay(const std::string& loaigiay) {
    this->loaigiay = loaigiay;
}

std::string Shoes::GetTheLoai() const { return "Giay"; }

void Shoes::XuatThongTin(std::ostream& o) const {
    Product::XuatThongTin(o);
    o << " | Size giay: " << sizegiay
      << " | Loai giay: " << loaigiay;
}

void Shoes::NhapThongTin(std::istream& i) {
    Product::NhapThongTin(i);

    std::cout << "Size giay: ";
    while (!(i >> sizegiay) || sizegiay <= 0) {
        if (i.eof()) return;
        i.clear();
        i.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Khong hop le, nhap lai: ";
    }

    std::cout << "Loai giay: ";
    std::getline(i >> std::ws, loaigiay);
}

double Shoes::GetGiaCuoi() const { return Product::GetGiaCuoi(); }