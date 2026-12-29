#pragma once

#include <string>
#include <iosfwd>
#include "product.h"

class Accessory : public Product {
private:
    std::string loaiphukien;

public:
    Accessory();
    Accessory(
        const std::string& maSP,
        const std::string& tenSP,
        const std::string& ThuongHieu,
        const std::string& mauSac,
        const std::string& ChatLieu,
        double gia,
        int soLuong,
        const std::string& loaiphukien
    );
    ~Accessory();
    std::string GetLoaiPhuKien() const;
    std::string GetChatLieu() const;
    void SetLoaiPhuKien(const std::string& loaiphukien);
    void SetChatLieu(const std::string& ChatLieu);
    std::string GetTheLoai() const override;
    void XuatThongTin(std::ostream& o) const override;
    void NhapThongTin(std::istream& i) override;
    double GetGiaCuoi() const override;
};
