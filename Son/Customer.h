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
<<<<<<< HEAD
    std::vector<Product*> TimKiemSanPham(
        const OnlineStore& store,
        const std::string& loai,
        const std::string& size, //phần size này không được gọi trong product vì size để riêng cho các lớp con,vậy nên gọi size thông qua product như này đc ko?//
        const std::string& mau,
        double giatu,
        double giaden
    ) const;
=======
    bool XemLichSuMuaHang(const OnlineStore& store, std::ostream& out) const;
>>>>>>> cbdf1b50b29502a8ff32b9cc17e3b0250a4b4eca
    Order* MuaNgay(OnlineStore& store, const std::vector<std::pair<std::string, int>>& dsMua, const Date& homnay);
    bool operator==(const Customer& c) const;
    friend std::ostream& operator<<(std::ostream& o, const Customer& c);
    friend std::istream& operator>>(std::istream& i, Customer& c);
};
