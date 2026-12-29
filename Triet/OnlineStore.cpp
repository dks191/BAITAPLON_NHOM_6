#include "OnlineStore.h"
#include "../Son/NgoaiLe.h"
#include <iostream>
#include "../Hoang/Clothes.h"
#include "../Hoang/Shoes.h"
#include "../Hoang/Accessory.h"
#include <memory>
#include <limits>
#include <utility>
#include "../Son/FileManager.h"
OnlineStore::OnlineStore() = default;
// ========== 1. KHACH HANG VA DUNG CHUNG ==========
Customer* OnlineStore::TimKhachHang (const std::string& ma){
    for (Customer& kh : dskhachhang){
        if(kh.GetMa() == ma){
            return &kh;
        }
    }
    return nullptr;
}
Product* OnlineStore::TimSanPhamTheoMa(const std::string& ma) const{
        for(const std::unique_ptr<Product>& sp : dssanpham){
            if(sp->GetMaSP() == ma){
                return sp.get();
            }
        }
        return nullptr;
}
std::vector<Product*> OnlineStore::TimKiemSanPham(const std::string& loai, const std::string& mau, 
double giatu,double giaden) const{
    std::vector<Product*> kq;
    for (const std::unique_ptr<Product>& sp : dssanpham){
        if (sp->GetTheLoai() == loai && sp->GetMauSac() == mau && sp->GetGiaCuoi() >= giatu
        && sp->GetGiaCuoi() <= giaden){
            kq.push_back(sp.get());
    }
}
    return kq;
}
Order* OnlineStore::TaoDonHang(const std::string& maKH, const std::vector<std::pair<std::string, int>>& dsMua,
const Date& homnay){
    Customer* kh = TimKhachHang(maKH);
    if (kh == nullptr){
        throw LoiDuLieu("Khach Hang Khong Ton Tai");
    }
    if (dsMua.empty()){
        throw LoiDuLieu("Danh Sach Mua Trong");
    }
    std::vector<std::pair<Product*, int>> dsHopLe;
    for (const std::pair<std::string, int> &item: dsMua){
        std::string maSp = item.first;
        int soLuong = item.second;
        if (soLuong<=0){
            throw LoiDuLieu("So Luong Mua Khong Hop Le");
        }
        Product* sp = TimSanPhamTheoMa(maSp);
        if (sp==nullptr){
            throw LoiDuLieu("San Pham Khong Ton Tai");
        }
        bool trung = false;
        for (std::pair<Product*, int>& p : dsHopLe){
            if (p.first == sp){
                if(soLuong > sp->GetSoLuong() - p.second){
                    throw LoiTonKho("Khong Du Hang");
                }
                p.second += soLuong;
                trung = true;
                break;
            }
    }
    if (trung == false){
        if (soLuong > sp->GetSoLuong()){
            throw LoiTonKho("Khong Du Hang");
        }
    dsHopLe.push_back(std::make_pair(sp, soLuong));
    }
    }
    std::vector<OrderItem> dsChiTiet;
    for (const std::pair<Product*, int>& p : dsHopLe){
        Product* sp = p.first;
        int soLuong = p.second;
        OrderItem ct(sp->GetMaSP(), sp->GetTenSP(), soLuong, sp->GetGiaCuoi());
        dsChiTiet.push_back(ct);
    }
    std::size_t stt = dsdonhang.size() + 1;
    std::string maDH;
    bool trungMa;
    do{
        maDH = "DH" + std::to_string(stt);
        trungMa = false;
        for (const Order& dh : dsdonhang){
            if (dh.GetMa() == maDH){
                trungMa = true;
                stt++;
                break;
            }
        }
    }while (trungMa == true);
    Order donhang(maDH, maKH, dsChiTiet, homnay, "Cho_Xu_Ly");
    dsdonhang.push_back(donhang);
    for (const std::pair<Product*, int>& p : dsHopLe){
        Product* sp = p.first;
        int soLuong = p.second;
        sp->SetSoLuong(sp->GetSoLuong() - soLuong);
    }
    return &dsdonhang.back();
}
bool OnlineStore::XemLichSuMuaHang(const std::string& ma, std::ostream& out)const{
    bool timThay = false;
    for (const Order& dh : dsdonhang){
        if (dh.GetMaKH() == ma){
            out << dh << '\n';
            timThay = true;
        }
    }
    return timThay;
}
// ==================== 2. NHAN VIEN ====================
bool OnlineStore::ThemSanPham(){
    int luachon;
    std::unique_ptr<Product> sp;
    std::cout << "1. Quan ao\n";
    std::cout << "2. Giay dep\n";
    std::cout << "3. Phu kien\n";
    std::cout << "Nhap loai san pham: ";
    std::cin >> luachon;    
    std::cin.ignore();
    switch(luachon){
        case 1:
        sp = std::make_unique<Clothes>();
        break;
        case 2:
        sp = std::make_unique<Shoes>();
        break;
        case 3:
        sp = std::make_unique<Accessory>();
        break;
        default:
        std::cout << "Lua chon khong hop le!\n";
        return false;
    }
    sp->NhapThongTin(std::cin);
    if(TimSanPhamTheoMa(sp->GetMaSP()) != nullptr){
        std::cout << "Ma san pham da ton tai!\n";
        return false;
    }
    dssanpham.push_back(std::move(sp));
    std::cout << "Them san pham thanh cong!\n";
    return true;
}
bool OnlineStore::SuaSanPham(){
    std::string ma;
    std::cout << "Nhap ma san pham can sua: ";
    std::cin >> ma;
    Product* sp = TimSanPhamTheoMa(ma);
    if(sp == nullptr){
    std::cout << "San pham khong ton tai!\n";
    return false;
    }
    std::cout << "Thong tin san pham hien tai:\n";
    sp->XuatThongTin(std::cout);
    std::cout << "\n";
    double gia;
    int soluong;
    std::string chatlieu;
    std::cout << "Nhap chat lieu moi: ";
    std::getline(std::cin >> std::ws, chatlieu);
    std::cout << "Nhap gia moi: ";
    std::cin >> gia;
    std::cout << "Nhap so luong moi: ";
    std::cin >> soluong;
    if(gia < 0 || soluong < 0 || chatlieu.empty()){
    std::cout << "Du lieu khong hop le!\n";
    return false;
    }
    sp->SetChatLieu(chatlieu);
    sp->SetGia(gia);
    sp->SetSoLuong(soluong);
    std::cout << "Sua san pham thanh cong!\n";
    return true;
}
bool OnlineStore::XoaSanPham(){
    std::string ma;
    std::cout << "Nhap ma san pham can xoa: ";
    std::cin >> ma;
    for(std::size_t i = 0; i < dssanpham.size(); i++){
        if(dssanpham[i]->GetMaSP() == ma){
        dssanpham.erase(dssanpham.begin() + i);
        std::cout << "Xoa san pham thanh cong!\n";
        return true;
    }
    }
    std::cout << "San pham khong ton tai!\n";
    return false;
}
void OnlineStore::XemDanhSachDonHang(std::ostream& out) const{
    if(dsdonhang.empty()){
    out << "Danh sach don hang trong!\n";
    return;
    }
    out << "DANH SACH DON HANG:\n";
    for(const Order& dh : dsdonhang){
        out << dh << '\n';
    }
}
void OnlineStore::DocDuLieu(){
    FileManager fm;
    dssanpham = fm.DocSanPham("SanPham.csv");
    dskhachhang = fm.DocKhachHang("KhachHang.csv");
    dsdonhang = fm.DocDonHang("DonHang.csv", "ChiTietDonHang.csv");
    dsnhaphang = fm.DocNhapHang("NhapHang.csv");
}
void OnlineStore::LuuDuLieu() const{
    FileManager fm;
if(!fm.LuuSanPham(dssanpham, "SanPham.csv")){
    throw LoiFile("Khong luu duoc san pham");
    }
if(!fm.LuuKhachHang(dskhachhang, "KhachHang.csv")){
    throw LoiFile("Khong luu duoc khach hang");
    }
if(!fm.LuuDonHang(dsdonhang, "DonHang.csv", "ChiTietDonHang.csv")){
        throw LoiFile("Khong luu duoc don hang");
    }
if(!fm.LuuNhapHang(dsnhaphang, "NhapHang.csv")){
        throw LoiFile("Khong luu duoc lich su nhap hang");
    }
}