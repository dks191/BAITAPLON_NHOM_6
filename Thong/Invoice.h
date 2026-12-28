#pragma once

#include <string>
#include <iosfwd>

class Order;

// donhang la con tro khong so huu; khong delete qua Invoice.
class Invoice {
private:
    std::string ma;
    Order* donhang;
    double thue;

public:
    Invoice();
    Invoice(const std::string& ma, Order* donhang, double thue);
    std::string GetMa() const;
    Order* GetDonHang() const;
    double GetThue() const;
    double GetThanhTien() const;
    void InHoaDon(std::ostream& o) const;
};
