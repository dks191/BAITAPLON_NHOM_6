#include "Clothes.h"
#include <iostream>

Clothes::Clothes() : Product() {}

Clothes::Clothes(const std::string& maSP, const std::string& tenSP,
                 const std::string& ThuongHieu, const std::string& mauSac,
                 const std::string& ChatLieu, double gia, int soLuong,
                 const std::string& size, const std::string& kieudang,
                 const std::string& gioitinh)
    : Product(maSP, tenSP, ThuongHieu, mauSac, ChatLieu, gia, soLuong),
      size(size), kieudang(kieudang), gioitinh(gioitinh) {}

Clothes::~Clothes() {}

bool Clothes::CheckNgoaiLe(std::string i) {
    return i == "S" || i == "M" || i == "L" || i == "XL" || i == "XXL";
}

std::string Clothes::GetSize() const { return size; }
std::string Clothes::GetChatLieu() const { return ChatLieu; }
std::string Clothes::GetKieuDang() const { return kieudang; }
std::string Clothes::GetGioiTinh() const { return gioitinh; }

void Clothes::SetChatLieu(const std::string& ChatLieu) { this->ChatLieu = ChatLieu; }
void Clothes::SetKieuDang(const std::string& kieudang) { this->kieudang = kieudang; }
void Clothes::SetGioiTinh(const std::string& gioitinh) { this->gioitinh = gioitinh; }

std::string Clothes::GetTheLoai() const { return "Quan ao"; }

void Clothes::XuatThongTin(std::ostream& o) const {
    Product::XuatThongTin(o);          // in phần chung trước
    o << " | Size: " << size
      << " | Kieu dang: " << kieudang
      << " | Gioi tinh: " << gioitinh;
}

void Clothes::NhapThongTin(std::istream& i) {
    Product::NhapThongTin(i);          // nhập phần chung trước

    std::cout << "Size (S, M, L, XL, XXL): ";
    while (std::getline(i >> std::ws, size) && !CheckNgoaiLe(size)) {
        std::cout << "Size khong hop le, nhap lai: ";
    }
    std::cout << "Kieu dang: ";
    std::getline(i >> std::ws, kieudang);
    std::cout << "Gioi tinh: ";
    std::getline(i >> std::ws, gioitinh);
}

double Clothes::GetGiaCuoi() const { return Product::GetGiaCuoi(); }