#pragma once

#include <string>
#include <fstream>
#include <vector>
#include <memory>
#include <map>
#include <sstream>
#include "..\Hoang\product.h"
#include "..\Hoang\clothes.h"
#include "..\Hoang\accessory.h"
#include "..\Hoang\shoes.h"
#include "NgoaiLe.h"
#include "Customer.h"
#include "..\Hoang\Order.h"
#include "../Thong/NhapHang.h"

// Đọc/ghi CSV; không ghi địa chỉ con trỏ vào file.
class FileManager {
public:
    bool LuuSanPham(const std::vector<std::unique_ptr<Product>>& ds, const std::string& tenfile) const;//done
    std::vector<std::unique_ptr<Product>> DocSanPham(const std::string& tenfile) const;//done

    bool LuuNhapHang(const std::vector<NhapHang>& ds, const std::string& tenfile) const;//done
    std::vector<NhapHang> DocNhapHang(const std::string& tenfile) const;//done

    bool LuuKhachHang(const std::vector<Customer>& ds, const std::string& tenfile) const;
    std::vector<Customer> DocKhachHang(const std::string& tenfile) const;//done

    bool LuuDonHang(const std::vector<Order>& ds, const std::string& tepDonHang, const std::string& tepChiTiet) const;//done
    std::vector<Order> DocDonHang(const std::string& tepDonHang, const std::string& tepChiTiet) const;//done
};
