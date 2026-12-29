#pragma once

#include <string>
#include <iostream>
#include <vector>
#include <utility>
#include <iosfwd>
#include "User.h"
#include "NgoaiLe.h"

class OnlineStore;
class Date;
class Order;
class Product;

class Customer : public User {
private:
    std::string sdt;
    std::string diachi;

public:
    Customer();
    Customer(const std::string& ma,
             const std::string& ten,
             const std::string& sdt,
             const std::string& diachi);

    std::string GetRole() const override;
    void Menu(OnlineStore& store) override;
    void MenuXacNhanDonHang(OnlineStore& store, const std::vector<std::pair<std::string, int>> &dsMua);
    void MenuMuaHang(OnlineStore& store);
    bool MenuThongTinChiTiet(Product * sp, int &soluong);
    void ThemVaoDsMua(Product * sp,std::vector<std::pair<std::string, int>> &dsMua,std::string ma,int soluong);

    void MenuTimKiem(const OnlineStore& store);
    std::string GetSDT() const;
    std::string GetDiaChi() const;

    bool KiemTraSDT() const;
    void SetSDT(const std::string& sdt);
    void SetDiaChi(const std::string& diachi);
    bool XemLichSuMuaHang(const OnlineStore& store,std::ostream& out) const;

    Order* MuaNgay(OnlineStore& store,const std::vector<std::pair<std::string, int>>& dsMua,const Date& homnay);

};