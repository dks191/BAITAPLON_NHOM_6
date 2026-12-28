#pragma once

#include <string>
#include <vector>
#include <utility>
#include <iosfwd>
#include "Employee.h"

class OnlineStore;
class Date;
class Product;
class Customer;
class Order;

// Ke thua cac chuc nang cua Employee va bo sung quyen quan ly.
class Manager : public Employee {
public:
    Manager();
    std::string GetRole() const override;
    void Menu(OnlineStore& store) override;
    double DoanhThuTheoNgay(const OnlineStore& store, const Date& ngay) const;
    std::vector<std::pair<std::string, int>> TopBanChay(const OnlineStore& store, int n) const;
    std::vector<Product*> SapHetHang(const OnlineStore& store, int nguong) const;
    void SapXepTheoGia(OnlineStore& store, bool tangdan);
    bool ThemKhachHang(OnlineStore& store, const Customer& kh);
    bool XemThongTinKhachHang(const OnlineStore& store, const std::string& ma, std::ostream& out) const;
    Order* TaoDonHang(
        OnlineStore& store,
        const std::string& maKH,
        const std::vector<std::pair<std::string, int>>& dsMua,
        const Date& homnay
    );
};
