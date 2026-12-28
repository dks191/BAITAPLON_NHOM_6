#pragma once

#include <string>
#include <vector>
#include <utility>
#include <iosfwd>
#include "Product.h"
#include "Customer.h"
#include "Order.h"
#include "Date.h"

// Quan ly vong doi Product*; cac con tro tra ve tu vector co the mat hieu luc khi vector thay doi.
class OnlineStore {
private:
    std::vector<Product*> dssanpham;
    std::vector<Customer> dskhachhang;
    std::vector<Order> dsdonhang;

public:
    OnlineStore();
    ~OnlineStore();
    OnlineStore(const OnlineStore&) = delete;
    OnlineStore& operator=(const OnlineStore&) = delete;
    bool ThemSanPham();
    bool SuaSanPham(const std::string& ma);
    bool XoaSanPham(const std::string& ma);
    Product* TimSanPhamTheoMa(const std::string& ma) const;
    std::vector<Product*> TimKiemSanPham(
        const std::string& loai,
        const std::string& size,
        const std::string& mau,
        double giatu,
        double giaden
    ) const;
    bool ThemKhachHang(const Customer& kh);
    Customer* TimKhachHang(const std::string& ma);
    bool KiemTraKhachHang(const std::string& ma) const;
    bool XemLichSuMuaHang(const std::string& ma, std::ostream& out) const;
    bool XemThongTinKhachHang(const std::string& ma, std::ostream& out) const;
    Order* TaoDonHang(const std::string& maKH, const std::vector<std::pair<std::string, int>>& dsMua, const Date& homnay);
    double DoanhThuTheoNgay(const Date& ngay) const;
    std::vector<std::pair<std::string, int>> TopBanChay(int n) const;
    std::vector<Product*> SapHetHang(int nguong) const;
    void SapXepTheoGia(bool tangdan);
    void DocDuLieu();
    void LuuDuLieu() const;
};
