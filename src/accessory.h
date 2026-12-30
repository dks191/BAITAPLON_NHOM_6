#pragma once

#include <iostream>
#include <string>
#include "product.h"

class Accessory : public Product
{
private:
    std::string loaiphukien;

public:
    Accessory();
    Accessory(const std::string& maSP, const std::string& tenSP, const std::string& ThuongHieu, const std::string& mauSac,
              const std::string& ChatLieu, double gia, int soLuong, const std::string& loaiphukien);

    std::string GetLoaiPhuKien() const;
    void SetLoaiPhuKien(const std::string& loaiMoi);

    std::string GetTheLoai() const override;
    void XuatThongTin(std::ostream& out) const override;
    void NhapThongTin(std::istream& in) override;
};
