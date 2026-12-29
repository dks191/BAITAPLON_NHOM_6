#pragma once
#include <string>
#include <vector>
#include <utility>
#include <memory>
#include <iosfwd>
#include <map>
#include <algorithm>
#include "../Hoang/product.h"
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
    Date ngayHienTai;
public:
    // ==================== KHOI TAO ====================
    OnlineStore();
    ~OnlineStore() = default;
    OnlineStore(const OnlineStore&) = delete;
    OnlineStore& operator=(const OnlineStore&) = delete;

    void SetNgayHienTai(const Date& ngay);
    const Date& GetNgayHienTai() const;
    // ==================== LUU TRU ====================as
    void DocDuLieu();
    void LuuDuLieu() const;
    // ========== 1. KHACH HANG VA DUNG CHUNG ==========
    Customer* TimKhachHang(const std::string& ma);
    Product* TimSanPhamTheoMa(const std::string& ma) const;
    std::vector<Product*> TimKiemSanPham(const std::string& loai,const std::string& mau, double giatu,
    double giaden) const;
    Order* TaoDonHang(const std::string& maKH, const std::vector<std::pair<std::string, int>>& dsMua,
    const Date& homnay);
    bool XemLichSuMuaHang(const std::string& ma, std::ostream& out) const;
    const std::vector<std::unique_ptr<Product>>& GetDanhSachSP() const;
    // ==================== 2. NHAN VIEN ====================
    bool ThemSanPham();
    bool SuaSanPham();
    bool XoaSanPham();
    void XemDanhSachDonHang(std::ostream& out) const;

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