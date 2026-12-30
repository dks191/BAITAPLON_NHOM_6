#include "product.h"
#include "NgoaiLe.h"
#include <limits>

Product::Product()
{
    gia = 0;
    soLuong = 0;
}

Product::Product(const std::string& maSP, const std::string& tenSP, const std::string& ThuongHieu, const std::string& mauSac,
                 const std::string& ChatLieu, double gia, int soLuong)
                 {
    if (maSP.empty() || tenSP.empty())
    {
        throw LoiDuLieu("Ma va ten san pham khong duoc rong!");
    }
    if (gia < 0)
    {
        throw LoiDuLieu("Gia san pham khong duoc am!");
    }
    if (soLuong < 0)
    {
        throw LoiDuLieu("So luong san pham khong duoc am!");
    }

    this->maSP = maSP;
    this->tenSP = tenSP;
    this->ThuongHieu = ThuongHieu;
    this->mauSac = mauSac;
    this->ChatLieu = ChatLieu;
    this->gia = gia;
    this->soLuong = soLuong;
}

std::string Product::GetMaSP() const
{
    return maSP;
}

std::string Product::GetTenSP() const
{
    return tenSP;
}

std::string Product::GetThuongHieu() const
{
    return ThuongHieu;
}

std::string Product::GetMauSac() const
{
    return mauSac;
}

std::string Product::GetChatLieu() const
{
    return ChatLieu;
}

double Product::GetGia() const
{
    return gia;
}

int Product::GetSoLuong() const
{
    return soLuong;
}

double Product::GetGiaCuoi() const
{
    return gia;
}

void Product::SetGia(double giaMoi)
{
    if (giaMoi < 0)
    {
        throw LoiDuLieu("Gia san pham khong duoc am!");
    }
    gia = giaMoi;
}

void Product::SetChatLieu(const std::string& chatLieuMoi)
{
    if (chatLieuMoi.empty())
    {
        throw LoiDuLieu("Chat lieu khong duoc rong!");
    }
    ChatLieu = chatLieuMoi;
}

void Product::SetSoLuong(int soLuongMoi)
{
    if (soLuongMoi < 0)
    {
        throw LoiTonKho("So luong ton kho khong duoc am!");
    }
    soLuong = soLuongMoi;
}

void Product::NhapThongTin(std::istream& in)
{
    std::cout << "Ma SP: ";
    in >> std::ws;
    std::getline(in, maSP);

    std::cout << "Ten SP: ";
    in >> std::ws;
    std::getline(in, tenSP);

    std::cout << "Thuong hieu: ";
    in >> std::ws;
    std::getline(in, ThuongHieu);

    std::cout << "Mau sac: ";
    in >> std::ws;
    std::getline(in, mauSac);

    std::cout << "Chat lieu: ";
    in >> std::ws;
    std::getline(in, ChatLieu);

    std::cout << "Gia: ";
    while (!(in >> gia) || gia < 0)
    {
        if (in.eof())
        {
            return;
        }
        in.clear();
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Gia khong hop le, nhap lai: ";
    }

    std::cout << "So luong: ";
    while (!(in >> soLuong) || soLuong < 0)
    {
        if (in.eof())
        {
            return;
        }
        in.clear();
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "So luong khong hop le, nhap lai: ";
    }
}

void Product::XuatThongTin(std::ostream& out) const
{
    out << "Ma SP      : " << maSP << '\n';
    out << "Ten SP     : " << tenSP << '\n';
    out << "Thuong hieu: " << ThuongHieu << '\n';
    out << "Mau sac    : " << mauSac << '\n';
    out << "Chat lieu  : " << ChatLieu << '\n';
    out << "The loai   : " << GetTheLoai() << '\n';
    out << "Gia        : " << GetGiaCuoi() << " VND\n";
    out << "Ton kho    : " << soLuong;
}

bool Product::operator==(const Product& other) const
{
    return maSP == other.maSP;
}

bool Product::operator<(const Product& other) const
{
    return GetGiaCuoi() < other.GetGiaCuoi();
}

std::ostream& operator<<(std::ostream& out, const Product& p)
{
    p.XuatThongTin(out);
    return out;
}

std::istream& operator>>(std::istream& in, Product& p)
{
    p.NhapThongTin(in);
    return in;
}
