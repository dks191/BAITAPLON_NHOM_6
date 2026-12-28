#pragma once

#include <string>
#include <vector>
#include <iosfwd>
#include "User.h"

class OnlineStore;
class Product;

// Tra cuu khach hang chi tra ve co/khong; lich su khong in thong tin ca nhan.
class Employee : public User {
public:
    Employee();
    std::string GetRole() const override;
    void Menu(OnlineStore& store) override;
    bool ThemSanPham(OnlineStore& store);
    bool SuaSanPham(OnlineStore& store, const std::string& ma);
    bool XoaSanPham(OnlineStore& store, const std::string& ma);
    Product* TimSanPhamTheoMa(const OnlineStore& store, const std::string& ma) const;
    std::vector<Product*> TimKiemSanPham(
        const OnlineStore& store,
        const std::string& loai,
        const std::string& size,
        const std::string& mau,
        double giatu,
        double giaden
    ) const;
    bool TimKhachHang(const OnlineStore& store, const std::string& ma) const;
    bool XemLichSuMuaHang(const OnlineStore& store, const std::string& ma, std::ostream& out) const;
};
