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
    void LuuDuLieu() const; // phan này để đks làm

    // ==================== 3. QUAN LY ====================

    bool ThemKhachHang(const Customer& kh);

    bool XemThongTinKhachHang(
        const std::string& ma,
        std::ostream& out
    ) const;

    bool NhapThemHang(
        const std::string& maSP,
        int soLuongNhap,
        const Date& ngay
    );

    double DoanhThuTheoKhoangThoiGian(
        const Date& tuNgay,
        const Date& denNgay
    ) const;

    std::vector<std::pair<std::string, int>> TopBanChay(
        int n
    ) const;

    std::vector<Product*> SapHetHang(int nguong) const;

    std::vector<Product*> SanPhamHetHang() const;

    void SapXepTheoGia(bool tangdan);
};