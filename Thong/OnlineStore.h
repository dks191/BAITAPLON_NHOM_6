#pragma once

#include <string>
#include <vector>
#include <utility>
#include <memory>
#include <iosfwd>
#include "Product.h"
#include "Customer.h"
#include "Order.h"
#include "NhapHang.h"
#include "Date.h"

// Sở hữu sản phẩm qua unique_ptr; các con trỏ trả về không sở hữu.
class OnlineStore {
private:
    std::vector<std::unique_ptr<Product>> dssanpham;
    std::vector<Customer> dskhachhang;
    std::vector<Order> dsdonhang;
    std::vector<NhapHang> dsnhaphang;

public:
    // Khởi tạo
    OnlineStore();
    ~OnlineStore() = default;
    OnlineStore(const OnlineStore&) = delete;
    OnlineStore& operator=(const OnlineStore&) = delete;
    // Lưu trữ
    void DocDuLieu();
    void LuuDuLieu() const;
    // 1. Khách hàng và dùng chung
    Customer* TimKhachHang(const std::string& ma);
    Product* TimSanPhamTheoMa(const std::string& ma) const;
    std::vector<Product*> TimKiemSanPham(const std::string& loai, const std::string& mau, double giatu, double giaden) const;
    Order* TaoDonHang(const std::string& maKH, const std::vector<std::pair<std::string, int>>& dsMua, const Date& homnay);
    bool XemLichSuMuaHang(const std::string& ma, std::ostream& out) const;
    // 2. Nhân viên
    bool ThemSanPham();
    bool SuaSanPham(const std::string& ma);
    bool XoaSanPham(const std::string& ma);
    void XemDanhSachDonHang(std::ostream& out) const;
    // 3. Quản lý
    bool ThemKhachHang(const Customer& kh);
    bool XemThongTinKhachHang(const std::string& ma, std::ostream& out) const;
    bool NhapThemHang(const std::string& maSP, int soLuongNhap, const Date& ngay);
    double DoanhThuTheoKhoangThoiGian(const Date& tuNgay, const Date& denNgay) const;
    std::vector<std::pair<std::string, int>> TopBanChay(int n) const;
    std::vector<Product*> SapHetHang(int nguong) const;
    std::vector<Product*> SanPhamHetHang() const;
    void SapXepTheoGia(bool tangdan);
};
