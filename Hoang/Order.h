#pragma once

#include <string>
#include <vector>
#include <iosfwd>
#include "OrderItem.h"
#include "Date.h"

// Moi don hang co mot ma khach hang va it nhat mot chi tiet.
class Order {
private:
    std::string ma;
    std::string maKH;
    std::vector<OrderItem> dsChiTiet;
    Date ngay;

public:
    Order(
        const std::string& ma,
        const std::string& maKH,
        const std::vector<OrderItem>& dsChiTiet,
        const Date& ngay,
        const std::string& trangthai
    );
    std::string GetMa() const;
    std::string GetMaKH() const;
    const std::vector<OrderItem>& GetDanhSachChiTiet() const;
    Date GetNgay() const;
    double TinhTongTien() const;
    friend std::ostream& operator<<(std::ostream& o, const Order& od);
};

