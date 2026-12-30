#pragma once

#include <iostream>
#include <string>

class OrderItem
{
private:
    std::string maSP;
    std::string tenSP;
    int soLuong;
    double donGiaMua;

public:
    OrderItem(const std::string& maSP, const std::string& tenSP, int soLuong, double donGiaMua);

    std::string GetMaSP() const;
    std::string GetTenSP() const;
    int GetSoLuong() const;
    double GetDonGiaMua() const;
    double TinhThanhTien() const;

    friend std::ostream& operator<<(std::ostream& out, const OrderItem& ct);
};
