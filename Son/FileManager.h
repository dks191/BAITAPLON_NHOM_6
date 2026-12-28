#pragma once

#include <string>
#include <vector>
#include "Product.h"
#include "Customer.h"
#include "Order.h"

// Luu don hang va chi tiet don hang vao hai tep rieng.
class FileManager {
public:
    bool LuuSanPham(const std::vector<Product*>& ds, const std::string& tenfile) const;
    std::vector<Product*> DocSanPham(const std::string& tenfile) const;
    bool LuuKhachHang(const std::vector<Customer>& ds, const std::string& tenfile) const;
    std::vector<Customer> DocKhachHang(const std::string& tenfile) const;
    bool LuuDonHang(const std::vector<Order>& ds, const std::string& tepDonHang, const std::string& tepChiTiet) const;
    std::vector<Order> DocDonHang(const std::string& tepDonHang, const std::string& tepChiTiet) const;
};
