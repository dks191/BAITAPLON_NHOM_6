#pragma once

#include <iostream>
#include <string>

// Lop co so da hinh cho cac san pham thoi trang
class Product
{
protected:
    std::string maSP;
    std::string tenSP;
    std::string ThuongHieu;
    std::string mauSac;
    std::string ChatLieu;
    double gia;
    int soLuong;

public:
    Product();
    Product(const std::string& maSP, const std::string& tenSP, const std::string& ThuongHieu, const std::string& mauSac,
            const std::string& ChatLieu, double gia, int soLuong);
    virtual ~Product() = default;

    std::string GetMaSP() const;
    std::string GetTenSP() const;
    std::string GetThuongHieu() const;
    std::string GetMauSac() const;
    std::string GetChatLieu() const;
    double GetGia() const;
    int GetSoLuong() const;

    void SetGia(double giaMoi);
    void SetChatLieu(const std::string& chatLieuMoi);
    void SetSoLuong(int soLuongMoi);

    virtual double GetGiaCuoi() const;
    virtual std::string GetTheLoai() const = 0;
    virtual void NhapThongTin(std::istream& in);
    virtual void XuatThongTin(std::ostream& out) const;

    bool operator==(const Product& other) const;
    bool operator<(const Product& other) const;
    friend std::ostream& operator<<(std::ostream& out, const Product& p);
    friend std::istream& operator>>(std::istream& in, Product& p);
};
