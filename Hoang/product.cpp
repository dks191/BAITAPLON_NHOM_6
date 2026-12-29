#include "product.h"
#include <iostream>
#include <limits>

Product::Product() : gia(0) , soLuong(0) {}
Product::Product(std::string maSP,std::string tenSP,std::string ThuongHieu,
        std::string mauSac,std::string ChatLieu,double gia,int soLuong)
        : maSP(maSP), tenSP(tenSP), ThuongHieu(ThuongHieu),
        mauSac(mauSac), ChatLieu(ChatLieu), gia(gia), soLuong(soLuong) {}

std::string Product::GetMaSP() const {return maSP;}
std::string Product::GetTenSP() const {return tenSP;}
std::string Product::GetThuongHieu() const {return ThuongHieu;}
double Product::GetGia() const {return gia;}
std::string Product::GetChatLieu() const { return ChatLieu;}
std::string Product::GetMauSac() const {return mauSac;}
int Product::GetSoLuong() const {return soLuong;}
std::string Product::GetSize() const {return "";}

void Product::SetSoLuong(int soLuong)
{
   if(soLuong >= 0){
    this->soLuong=soLuong;
   }
   else{
    std::cout << "So luong khong hop le!" << std::endl;
   }
}

void Product::SetGia(double gia)
{
    if (gia >= 0) {
        this->gia = gia;
    }
    else {
        std::cout << "Gia khong hop le!" << std::endl;
    }
}

void Product::SetChatLieu(const std::string& ChatLieu)
{
    this->ChatLieu = ChatLieu;
}

double Product::GetGiaCuoi() const {return gia;}
std::string Product::GetTheLoai() const {return "San pham";}

void Product::NhapThongTin(std::istream& in) {
    std::cout << "Ma SP: ";
    std::getline(in >> std::ws, maSP);   // ws: bỏ dấu xuống dòng còn thừa
    std::cout << "Ten SP: ";
    std::getline(in >> std::ws, tenSP);
    std::cout << "Thuong hieu: ";
    std::getline(in >> std::ws, ThuongHieu);
    std::cout << "Mau sac: ";
    std::getline(in >> std::ws, mauSac);
    std::cout << "Chat lieu: ";
    std::getline(in >> std::ws, ChatLieu);

    std::cout << "Gia: ";
    while (!(in >> gia) || gia < 0) {
        if (in.eof()) return;
        in.clear();
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Khong hop le, nhap lai: ";
    }

    std::cout << "So luong: ";
    while (!(in >> soLuong) || soLuong < 0) {
        if (in.eof()) return;
        in.clear();
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Khong hop le, nhap lai: ";
    }
}

void Product::XuatThongTin(std::ostream& out) const {
    out << "Ma SP: " << maSP
        << " | Ten: " << tenSP
        << " | Thuong hieu: " << ThuongHieu
        << " | Mau: " << mauSac
        << " | Chat lieu: " << ChatLieu
        << " | The loai: " << GetTheLoai()
        << " | Gia: " << GetGiaCuoi()
        << " | SL: " << soLuong;
}

bool Product::operator==(const Product& other) const {
    return maSP == other.maSP;              
}

bool Product::operator<(const Product& other) const {
    return GetGiaCuoi() < other.GetGiaCuoi();   
}

std::ostream& operator<<(std::ostream& out, const Product& p) {
    p.XuatThongTin(out);
    return out;
}

std::istream& operator>>(std::istream& in, Product& p) {
    p.NhapThongTin(in);
    return in;
}