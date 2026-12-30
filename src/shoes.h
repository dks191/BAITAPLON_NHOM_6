#pragma once

#include <iostream>
#include <string>
#include "product.h"

class Shoes : public Product
{
private:
    int sizegiay;
    std::string loaigiay;

public:
    Shoes();
    Shoes(const std::string& maSP, const std::string& tenSP, const std::string& ThuongHieu, const std::string& mauSac,
          const std::string& ChatLieu, double gia, int soLuong, int sizegiay, const std::string& loaigiay);

    int GetSizeGiay() const;
    std::string GetLoaiGiay() const;
    void SetSizeGiay(int sizeMoi);
    void SetLoaiGiay(const std::string& loaiMoi);

    std::string GetTheLoai() const override;
    void XuatThongTin(std::ostream& out) const override;
    void NhapThongTin(std::istream& in) override;
};
