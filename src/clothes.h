#pragma once

#include <iostream>
#include <string>
#include "product.h"

class Clothes : public Product
{
private:
    std::string kieudang;
    std::string gioitinh;

public:
    Clothes();
    Clothes(const std::string& maSP, const std::string& tenSP, const std::string& ThuongHieu, const std::string& mauSac,
            const std::string& ChatLieu, double gia, int soLuong, const std::string& kieudang, const std::string& gioitinh);

    std::string GetKieuDang() const;
    std::string GetGioiTinh() const;
    void SetKieuDang(const std::string& kieuDangMoi);
    void SetGioiTinh(const std::string& gioiTinhMoi);

    std::string GetTheLoai() const override;
    void XuatThongTin(std::ostream& out) const override;
    void NhapThongTin(std::istream& in) override;
};
