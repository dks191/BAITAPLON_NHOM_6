#pragma once

#include <iostream>
#include <string>
#include <vector>
#include "Date.h"
#include "OrderItem.h"

class Order
{
private:
    std::string ma;
    std::string maKH;
    std::vector<OrderItem> dsChiTiet;
    Date ngay;

public:
    Order(const std::string& ma, const std::string& maKH, const std::vector<OrderItem>& dsChiTiet, const Date& ngay);

    std::string GetMa() const;
    std::string GetMaKH() const;
    const std::vector<OrderItem>& GetDanhSachChiTiet() const;
    Date GetNgay() const;
    double TinhTongTien() const;

    friend std::ostream& operator<<(std::ostream& out, const Order& od);
};
