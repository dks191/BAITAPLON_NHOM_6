#pragma once

#include <string>
#include <iosfwd>
#include "Product.h"

class Clothes : public Product {
private:
    std::string size;
    std::string kieudang;
    std::string gioitinh;

public:
    Clothes();
    Clothes(
        const std::string& maSP,
        const std::string& tenSP,
        const std::string& ThuongHieu,
        const std::string& mauSac,
        const std::string& ChatLieu,
        double gia,
        int soLuong,
        const std::string& size,
        const std::string& kieudang,
        const std::string& gioitinh
    );
    ~Clothes();
    bool CheckNgoaiLe(std::string i);
    std::string GetChatLieu() const;
    std::string GetKieuDang() const;
    std::string GetGioiTinh() const;
    void SetChatLieu(const std::string& ChatLieu);
    void SetKieuDang(const std::string& kieudang);
    void SetGioiTinh(const std::string& gioitinh);
    std::string GetTheLoai() const override;
    void XuatThongTin(std::ostream& o) const override;
    void NhapThongTin(std::istream& i) override;
    double GetGiaCuoi() const override;
    std::string GetSize() const override;
};
