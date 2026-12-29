#include "accessory.h"
#include <iostream>
#include <limits>

Accessory::Accessory() : Product() {}
Accessory::Accessory(const std::string& maSP,const std::string& tenSP, const std::string& ThuongHieu,
                    const std::string& mauSac, const std::string& ChatLieu, double gia,
                    int soLuong, const std::string& loaiphukien)
                    : Product(maSP,tenSP,ThuongHieu,mauSac,ChatLieu,gia,soLuong),
                    loaiphukien(loaiphukien){}
Accessory::~Accessory()  {}

std::string Accessory::GetLoaiPhuKien() const {return loaiphukien; }
std::string Accessory::GetChatLieu() const {return ChatLieu;}

void Accessory::SetLoaiPhuKien(const std::string& loaiphukien){
    this->loaiphukien=loaiphukien;
}

void Accessory::SetChatLieu(const std::string& ChatLieu){
    this->ChatLieu = ChatLieu;
}

std::string Accessory::GetTheLoai() const {return "Phu Kien";}

void Accessory::XuatThongTin(std::ostream& o) const {
    Product::XuatThongTin(o);
    o << "| Loai phu kien: " << loaiphukien;
}

void Accessory::NhapThongTin(std::istream& i) {
    Product::NhapThongTin(i);
    std::cout << "Nhap loai phu kien: ";
    std::getline(i>>std::ws,loaiphukien);
}

double Accessory::GetGiaCuoi() const {return Product::GetGiaCuoi();}