#pragma once

#include <memory>
#include <string>
#include <vector>
#include "Customer.h"
#include "Order.h"
#include "product.h"

// Lop chi dam nhan viec doc va ghi file CSV (nguyen ly SRP)
class FileManager
{
public:
    bool LuuSanPham(const std::vector<std::unique_ptr<Product>>& ds, const std::string& tenfile) const;
    std::vector<std::unique_ptr<Product>> DocSanPham(const std::string& tenfile) const;

    bool LuuKhachHang(const std::vector<Customer>& ds, const std::string& tenfile) const;
    std::vector<Customer> DocKhachHang(const std::string& tenfile) const;

    bool LuuDonHang(const std::vector<Order>& ds, const std::string& tepDonHang, const std::string& tepChiTiet) const;
    std::vector<Order> DocDonHang(const std::string& tepDonHang, const std::string& tepChiTiet) const;
};
