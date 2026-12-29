#include "Invoice.h"
#include "..\Hoang\Order.h"
#include <iostream>
using namespace std;

Invoice :: Invoice(): ma{""}, donhang{nullptr}, thue{0.0} {}
Invoice :: Invoice(const string &ma, Order* donhang, double thue): ma{ma}, donhang{donhang}, thue{thue} {}
string Invoice :: GetMa() const{
    return ma;
}
Order* Invoice :: GetDonHang() const {
    return donhang;
}
double Invoice :: GetThue() const {
    return thue;
}
double Invoice :: GetThanhTien() const {
    if(donhang==nullptr) return 0.0;
    double tienhang = donhang->TinhTongTien();
    return tienhang + tienhang*thue;
}
void Invoice::InHoaDon(ostream& o) const {
    o << "==================================================\n";
    o << "                 HOA DON BAN HANG                 \n";
    o << "==================================================\n";
    o << "Ma hoa don     : " << ma << "\n";

    if (donhang != nullptr) {
        o << "Ma don hang    : " << donhang->GetMa() << "\n";
        o << "Ma khach hang  : " << donhang->GetMaKH() << "\n";
        o << "Ngay dat hang  : " << donhang->GetNgay() << "\n";
        o << "Trang thai     : " << donhang->GetTrangThai() << "\n";
        o << "--------------------------------------------------\n";
        o << "CHI TIET SAN PHAM:\n";

        const vector<OrderItem>& ds = donhang->GetDanhSachChiTiet();
        for (size_t i = 0; i < ds.size(); ++i) {
            o << "  " << (i + 1) << ". " << ds[i] << "\n";
        }

        double tienHang = donhang->TinhTongTien();
        double tienThue = tienHang * thue;

        o << "--------------------------------------------------\n";
        o << "Tien hang      : " << tienHang << " VND\n";
        o << "Thue VAT (" << (thue * 100) << "%) : " << tienThue << " VND\n";
        o << "TONG THANH TOAN: " << GetThanhTien() << " VND\n";
    } else {
        o << "Don hang       : (Khong co du lieu)\n";
        o << "TONG THANH TOAN: 0 VND\n";
    }
    o << "==================================================\n";
}


