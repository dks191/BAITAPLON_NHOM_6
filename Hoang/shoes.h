#pragma once

#include <string>
#include <iosfwd>
#include "Product.h"

class Shoes : public Product {
private:
    int sizegiay;
    std::string loaigiay;

public:
    Shoes();
    Shoes(
        const std::string& maSP,
        const std::string& tenSP,
        const std::string& ThuongHieu,
        const std::string& mauSac,
        const std::string& chatlieu,
        double gia,
        int soLuong,
        int sizegiay,
        const std::string& loaigiay
    );
    ~Shoes();
    int GetSizeGiay() const;
    std::string GetLoaiGiay() const;
    void SetSizeGiay(int sizegiay);
    void SetLoaiGiay(const std::string& loaigiay);
    std::string GetTheLoai() const override;
    void XuatThongTin(std::ostream& o) const override;
    void NhapThongTin(std::istream& i) override;
    double GetGiaCuoi() const override;
    std::string GetSize() const override;
};
