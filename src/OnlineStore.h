#pragma once

#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include "Customer.h"
#include "Date.h"
#include "Order.h"
#include "product.h"

class OnlineStore
{
private:
    std::vector<std::unique_ptr<Product>> dssanpham;
    std::vector<Customer> dskhachhang;
    std::vector<Order> dsdonhang;
    Date ngayHienTai;

public:
    OnlineStore() = default;
    ~OnlineStore() = default;
    OnlineStore(const OnlineStore&) = delete;
    OnlineStore& operator=(const OnlineStore&) = delete;

    void SetNgayHienTai(const Date& ngay);
    const Date& GetNgayHienTai() const;

    // Doc / luu du lieu
    void DocDuLieu();
    void LuuDuLieu() const;

    // Chuc nang dung chung & khach hang
    Customer* TimKhachHang(const std::string& ma);
    Product* TimSanPhamTheoMa(const std::string& ma) const;
    void InDanhSachSP(std::ostream& out) const;
    Order* TaoDonHang(const std::string& maKH, const std::vector<std::pair<std::string, int>>& dsMua, const Date& homnay);
    bool XemLichSuMuaHang(const std::string& maKH, std::ostream& out) const;
    const std::vector<std::unique_ptr<Product>>& GetDanhSachSP() const;

    // Chuc nang quan ly
    bool ThemSanPham();
    bool SuaSanPham();
    bool XoaSanPham();
    bool NhapThemHang(const std::string& maSP, int soLuongNhap);
    void XemDanhSachDonHang(std::ostream& out) const;
    bool ThemKhachHang(const Customer& kh);
    bool XemThongTinKhachHang(const std::string& ma, std::ostream& out) const;

    // Thong ke va sap xep
    double DoanhThuTheoKhoangThoiGian(const Date& tuNgay, const Date& denNgay) const;
    std::vector<std::pair<std::string, int>> TopBanChay(int n) const;
    std::vector<Product*> SapHetHang(int nguong) const;
    std::vector<Product*> SanPhamHetHang() const;
    void SapXepTheoGia(bool tangdan);
};
