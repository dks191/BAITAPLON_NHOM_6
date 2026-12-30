#pragma once

#include <iostream>
#include <string>

class Order;

// Quan he Association (lien ket co huong):
// Invoice chi giu con tro tham chieu khong so huu toi Order (khong delete donhang).
// Khi huy Invoice, don hang van ton tai doc lap trong OnlineStore.
class Invoice
{
private:
    std::string ma;
    const Order* donhang;
    double thue;

public:
    Invoice();
    Invoice(const std::string& ma, const Order* donhang, double thue);

    std::string GetMa() const;
    const Order* GetDonHang() const;
    double GetThue() const;
    double GetThanhTien() const;

    void InHoaDon(std::ostream& out) const;
};
