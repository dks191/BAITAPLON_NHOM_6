#include "Order.h"
#include <iostream>
#include <string>
#include <vector>

Order::Order(const std::string& ma, const std::string& maKH,
            const std::vector<OrderItem>& dsChiTiet,const Date& ngay,
            const std::string& trangthai)
            : ma(ma),maKH(maKH),dsChiTiet(dsChiTiet),ngay(ngay){}
        

std::string Order::GetMa() const {return ma;}
std::string Order::GetMaKH() const {return maKH;}
const std::vector<OrderItem>& Order::GetDanhSachChiTiet() const {return dsChiTiet;}
Date Order::GetNgay() const {return ngay;}

double Order::TinhTongTien() const{
    double tongTien=0;
    for(const OrderItem& ct:dsChiTiet){
        tongTien += ct.TinhThanhTien();
    }
    return tongTien;
}

std::ostream& operator<<(std::ostream& o, const Order& od){
    o << " | Ma: " << od.ma;
    o << " | Ma khach hang: " << od.maKH;
    o << " | Danh sach: \n";
    for (const OrderItem& ct : od.dsChiTiet) {
        o << "   - " << ct << "\n";
    } 
    o << " | Ngay: " << od.ngay;
    o << " | Tong tien: " << od.TinhTongTien(); 
    return o;
}