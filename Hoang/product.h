#pragma once

#include <string>
#include <iosfwd>

// Lớp cơ sở đa hình; chất liệu dùng chung; chỉ Shoes có size giày.
class Product {
protected:
    std::string maSP;
    std::string tenSP;
    std::string ThuongHieu;
    std::string mauSac;
    std::string chatlieu;
    double gia;
    int soLuong;

public:
    Product();
    Product(
        std::string maSP,
        std::string tenSP,
        std::string ThuongHieu,
        std::string mauSac,
        std::string chatlieu,
        double gia,
        int soLuong
    );
    virtual ~Product() = default;
    std::string GetMaSP() const;
    std::string GetTenSP() const;
    std::string GetThuongHieu() const;
    double GetGia() const;
    void SetGia(double gia);
    std::string GetChatLieu() const;
    void SetChatLieu(const std::string& chatlieu);
    std::string GetMauSac() const;
    int GetSoLuong() const;
    void SetSoLuong(int soLuong);
    std::string GetThuongHieu() const;
    virtual double GetGiaCuoi() const;
    virtual std::string GetTheLoai() const;
    virtual void NhapThongTin(std::istream& in);
    virtual void XuatThongTin(std::ostream& out) const;
    bool operator==(const Product& other) const;
    bool operator<(const Product& other) const;
    friend std::ostream& operator<<(std::ostream& out, const Product& p);
    friend std::istream& operator>>(std::istream& in, Product& p);
    virtual std::string GetSize() const;
};
