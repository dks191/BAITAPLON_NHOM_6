#pragma once

#include <string>
#include <vector>
#include <utility>
#include <iosfwd>
#include "User.h"
#include "NgoaiLe.h"

class OnlineStore;
class Date;
class Order;

// Lịch sử mua hàng chỉ dùng mã của khách đang đăng nhập.
class Customer : public User {
private:
    std::string sdt;
    std::string diachi;

public:
    Customer();
    Customer(const std::string& ma, const std::string& ten, const std::string& sdt, const std::string& diachi);
    std::string GetRole() const override;
    void Menu(OnlineStore& store) override;
    std::string GetSDT() const;
    std::string GetDiaChi() const;
    void SetSDT(const std::string& sdt);
    void SetDiaChi(const std::string& diachi);
    bool KiemTraSDT() const;
    bool XemLichSuMuaHang(const OnlineStore& store, std::ostream& out) const;
    Order* MuaNgay(OnlineStore& store, const std::vector<std::pair<std::string, int>>& dsMua, const Date& homnay);
    bool operator==(const Customer& c) const;
    friend std::ostream& operator<<(std::ostream& o, const Customer& c);
    friend std::istream& operator>>(std::istream& i, Customer& c);
};
