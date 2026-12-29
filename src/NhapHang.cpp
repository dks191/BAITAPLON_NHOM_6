#include "NhapHang.h"
#include <iostream>

NhapHang::NhapHang(const Date& ngay, const std::string& maSP, int soluongnhap, Product* sanpham):
    ngay{ngay}, maSP{maSP}, soluongnhap{soluongnhap}, sanpham{sanpham}{}
Date NhapHang::GetNgay() const {
    return ngay;
}
Product* NhapHang::GetSanPham() const {
    return sanpham;
}
std::string NhapHang::GetMaSP() const {
    return maSP;
}
int NhapHang::GetSoLuongNhap() const {
    return soluongnhap;
}
void NhapHang::GanSanPham(Product* sp) {
    sanpham = sp;
}