#pragma once

#include <string>
#include <vector>
#include <utility>
#include <memory>
#include <iosfwd>

#include "../Hoang/Product.h"
#include "../Hoang/Order.h"
#include "../Son/Customer.h"
#include "../Son/Date.h"
#include "../Thong/NhapHang.h"

class OnlineStore {
private:
    std::vector<std::unique_ptr<Product>> dssanpham;
    std::vector<Customer> dskhachhang;
    std::vector<Order> dsdonhang;
    std::vector<NhapHang> dsnhaphang;

public:
    // ==================== KHOI TAO ====================

    OnlineStore();
    ~OnlineStore() = default;

    OnlineStore(const OnlineStore&) = delete;
    OnlineStore& operator=(const OnlineStore&) = delete;

    // ==================== LUU TRU ====================

    void DocDuLieu();
    void LuuDuLieu() const; // // phan này để đks làm

    // ========== 1. KHACH HANG VA DUNG CHUNG ==========

    Customer* TimKhachHang(const std::string& ma);

    Product* TimSanPhamTheoMa(
        const std::string& ma
    ) const;

    std::vector<Product*> TimKiemSanPham(
        const std::string& loai,
        const std::string& mau,
        double giatu,
        double giaden
    ) const;

    Order* TaoDonHang(
        const std::string& maKH,
        const std::vector<std::pair<std::string, int>>& dsMua,
        const Date& homnay
    );

    bool XemLichSuMuaHang(
        const std::string& ma,
        std::ostream& out
    ) const;

    // ==================== 2. NHAN VIEN ====================

    bool ThemSanPham();

    bool SuaSanPham(const std::string& ma);

    bool XoaSanPham(const std::string& ma);

    void XemDanhSachDonHang(std::ostream& out) const;
};