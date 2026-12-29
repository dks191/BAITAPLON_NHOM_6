#include "OrderItem.h"
#include <iostream>
#include <limits>

OrderItem::OrderItem(const std::string& maSP,const std::string& tenSP,
                    int soLuong,double donGiaMua)
                    : maSP(maSP),tenSP(tenSP),soLuong(soLuong),donGiaMua(donGiaMua) {}

std::string OrderItem::GetMaSP() const {return maSP;}
std::string OrderItem::GetTenSP() const {return tenSP;}
int OrderItem::GetSoLuong() const {return soLuong;}
double OrderItem::GetDonGiaMua() const {return donGiaMua;}
double OrderItem::TinhThanhTien() const {
    return soLuong * donGiaMua;
}

std::ostream& operator<<(std::ostream& o,const OrderItem& ct){
    o << " | Ma san pham: " << ct.maSP;
    o << " | Ten san pham: " << ct.tenSP;
    o << " | So luong san pham: " << ct.soLuong;
    o << " | Don gia: " << ct.donGiaMua;
    o << " | Thanh tien: " << ct.TinhThanhTien();
    return o;
}