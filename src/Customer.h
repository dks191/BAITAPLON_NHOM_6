#pragma once

#include <iostream>
#include <string>
#include <utility>
#include <vector>
#include "User.h"

class OnlineStore;
class Date;
class Order;

class Customer : public User
{
private:
    std::string sdt;
    std::string diachi;

    void MenuMuaHang(OnlineStore& store);
    void MenuTimKiem(const OnlineStore& store) const;

public:
    Customer();
    Customer(const std::string& ma, const std::string& ten, const std::string& sdt, const std::string& diachi);

    std::string GetSDT() const;
    std::string GetDiaChi() const;
    void SetSDT(const std::string& sdtMoi);
    void SetDiaChi(const std::string& diaChiMoi);

    bool KiemTraSDT() const;
    static bool KiemTraSDT(const std::string& soDT);

    std::string GetRole() const override;
    void Menu(OnlineStore& store) override;

    Order* MuaNgay(OnlineStore& store, const std::vector<std::pair<std::string, int>>& dsMua, const Date& homnay);
};
