#pragma once

#include <string>
#include "Date.h"

class Product;

// sanpham là con trỏ không sở hữu; giữ maSP để lưu lịch sử nhập.
class NhapHang {
private:
    Date ngay;
    Product* sanpham;
    std::string maSP;
    int soLuongNhap;

public:
    NhapHang(const Date& ngay, const std::string& maSP, int soLuongNhap, Product* sanpham = nullptr);
    Date GetNgay() const;
    Product* GetSanPham() const;
    std::string GetMaSP() const;
    int GetSoLuongNhap() const;
    void GanSanPham(Product* sp);
};
