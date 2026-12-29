#pragma once

#include <string>
#include "..\Son\Date.h"

class Product;

// sanpham là con trỏ không sở hữu; giữ maSP để lưu lịch sử nhập.
class NhapHang {
private:
    Date ngay;
    Product* sanpham;
    std::string maSP;
    int soluongnhap;

public:
    NhapHang(const Date& ngay, const std::string& maSP, int soluongnhap, Product* sanpham = nullptr);
    Date GetNgay() const;
    Product* GetSanPham() const;
    std::string GetMaSP() const;
    int GetSoLuongNhap() const;
    void GanSanPham(Product* sp);
};
