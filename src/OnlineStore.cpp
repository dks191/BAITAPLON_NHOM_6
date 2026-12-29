#include "OnlineStore.h"
#include "NgoaiLe.h"
#include <iostream>
#include "clothes.h"
#include "shoes.h"
#include "accessory.h"
#include <memory>
#include <limits>
#include <utility>
#include "FileManager.h"
#include "NhapLieu.h"
OnlineStore::OnlineStore() = default;

void OnlineStore::SetNgayHienTai(const Date& ngay)
{
    ngayHienTai = ngay;
}

const Date& OnlineStore::GetNgayHienTai() const
{
    return ngayHienTai;
}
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
        maDH = "DH" + std::string(stt < 10 ? "00" : (stt < 100 ? "0" : "")) + std::to_string(stt);
        trungMa = false;
        for (const Order& dh : dsdonhang){
            if (dh.GetMa() == maDH){
                trungMa = true;
                stt++;
                break;
            }
        }
    }while (trungMa == true);
    Order donhang(maDH, maKH, dsChiTiet, homnay);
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
            out << dh << "\n\n";   // moi don hang cach nhau 1 dong trong
            timThay = true;
        }
    }
    return timThay;
}

const std::vector<std::unique_ptr<Product>>& OnlineStore::GetDanhSachSP() const
{
    return dssanpham;
}
// ==================== 2. NHAN VIEN ====================
bool OnlineStore::ThemSanPham(){
    int luachon;
    std::unique_ptr<Product> sp;
    std::cout << "1. Quan ao\n";
    std::cout << "2. Giay dep\n";
    std::cout << "3. Phu kien\n";
    std::cout << "Nhap loai san pham: ";
    luachon = NhapLuaChon();    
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
bool OnlineStore::SuaSanPham()
{
    std::string ma;
    std::cout << "Nhap ma san pham can sua: ";
    std::cin >> ma;

    Product* sp = TimSanPhamTheoMa(ma);

    if (sp == nullptr)
    {
        std::cout << "San pham khong ton tai!\n";
        return false;
    }

    std::cout << "Thong tin san pham hien tai:\n";
    sp->XuatThongTin(std::cout);

    double gia;
    std::string chatlieu;

    std::cout << "\nNhap chat lieu moi: ";
    std::getline(std::cin >> std::ws, chatlieu);

    std::cout << "Nhap gia moi: ";
    gia = NhapSoThuc();

    if (gia < 0 || chatlieu.empty())
    {
        std::cout << "Du lieu khong hop le!\n";
        return false;
    }

    sp->SetChatLieu(chatlieu);
    sp->SetGia(gia);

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
        out << dh << "\n\n";   // moi don hang cach nhau 1 dong trong
    }
}
void OnlineStore::DocDuLieu(){
    FileManager fm;
    dssanpham = fm.DocSanPham("data/SanPham.csv");
    dskhachhang = fm.DocKhachHang("data/KhachHang.csv");
    dsdonhang = fm.DocDonHang("data/DonHang.csv", "data/ChiTietDonHang.csv");
    dsnhaphang = fm.DocNhapHang("data/NhapHang.csv");
}
void OnlineStore::LuuDuLieu() const{
    FileManager fm;
if(!fm.LuuSanPham(dssanpham, "data/SanPham.csv")){
    throw LoiFile("Khong luu duoc san pham");
    }
if(!fm.LuuKhachHang(dskhachhang, "data/KhachHang.csv")){
    throw LoiFile("Khong luu duoc khach hang");
    }
if(!fm.LuuDonHang(dsdonhang, "data/DonHang.csv", "data/ChiTietDonHang.csv")){
        throw LoiFile("Khong luu duoc don hang");
    }
if(!fm.LuuNhapHang(dsnhaphang, "data/NhapHang.csv")){
        throw LoiFile("Khong luu duoc lich su nhap hang");
    }
}
//==================3.========================
bool OnlineStore::ThemKhachHang(const Customer& kh)
{
    if (kh.GetMa().empty())
        return false;
    for (const Customer& c : dskhachhang)
    {
        if (c.GetMa() == kh.GetMa())
            return false;
    }
    if (!kh.KiemTraSDT())
        return false;

    dskhachhang.push_back(kh);
    return true;
}

bool OnlineStore::XemThongTinKhachHang(
    const std::string& ma,
    std::ostream& out) const
{
    for (const Customer& kh : dskhachhang)
    {
        if (kh.GetMa() == ma)
        {
            out << "Ma khach hang: " << kh.GetMa() << '\n';
            out << "Ten khach hang: " << kh.GetTen() << '\n';
            out << "So dien thoai: " << kh.GetSDT() << '\n';
            out << "Dia chi: " << kh.GetDiaChi() << '\n';

            return true;
        }
    }

    return false;
}

bool OnlineStore::NhapThemHang(
    const std::string& maSP,
    int soLuongNhap,
    const Date& ngay
)
{
    if (soLuongNhap <= 0 || !ngay.hople())
        return false;

    Product* sp = TimSanPhamTheoMa(maSP); // tạn dụng hàm này của triết 

    if (sp == nullptr)
        return false;

    int soLuongMoi = sp->GetSoLuong() + soLuongNhap;

    dsnhaphang.emplace_back(
        ngay,
        maSP,
        soLuongNhap,
        sp
    );

    sp->SetSoLuong(soLuongMoi);

    return true;
}
// 4. Thong ke doanh thu theo khoang thoi gian
double OnlineStore::DoanhThuTheoKhoangThoiGian(
    const Date& tuNgay,
    const Date& denNgay
) const
{
    if (!tuNgay.hople() || !denNgay.hople())
        return 0;

    if (denNgay < tuNgay)
        return 0;

    double doanhThu = 0;

    for (const Order& dh : dsdonhang)
    {
        Date ngay = dh.GetNgay();

        if (!(ngay < tuNgay) && !(denNgay < ngay))
        {
            doanhThu += dh.TinhTongTien();
        }
    }

    return doanhThu;
}


// 5. Thong ke top san pham ban chay
std::vector<std::pair<std::string, int>>
OnlineStore::TopBanChay(int n) const
{
    if (n <= 0)
        return {};

    std::map<std::string, int> thongKe;
    // Thong ke so luong ban cua tung san pham
    for (const Order& dh : dsdonhang)
    {
        for (const OrderItem& ct : dh.GetDanhSachChiTiet())
        {
            thongKe[ct.GetMaSP()] += ct.GetSoLuong();
        }
    }
    // Chuyen map sang vector
    std::vector<std::pair<std::string, int>> ketQua(
        thongKe.begin(),
        thongKe.end()
    );
    // Sap xep theo so luong ban giam dan
    std::sort(
        ketQua.begin(),
        ketQua.end(),
        [](const std::pair<std::string, int>& a,
           const std::pair<std::string, int>& b)
        {
            if (a.second == b.second)
                return a.first < b.first;

            return a.second > b.second;
        }
    );
    // Chi lay n san pham ban chay nhat
    if (ketQua.size() > static_cast<std::size_t>(n))
    {
        ketQua.resize(n);
    }

    return ketQua;
}

// 6. Danh sach san pham sap het hang
std::vector<Product*> OnlineStore::SapHetHang(
    int nguong
) const
{
    std::vector<Product*> ketQua;

    if (nguong <= 0)
        return ketQua;

    for (const auto& sp : dssanpham)
    {
        if (sp->GetSoLuong() > 0 &&
            sp->GetSoLuong() <= nguong)
        {
            ketQua.push_back(sp.get());
        }
    }

    return ketQua;
}


// 7. Danh sach san pham het hang
std::vector<Product*> OnlineStore::SanPhamHetHang() const
{
    std::vector<Product*> ketQua;

    for (const auto& sp : dssanpham)
    {
        if (sp->GetSoLuong() == 0)
        {
            ketQua.push_back(sp.get());
        }
    }

    return ketQua;
}


// 8. Sap xep san pham theo gia
void OnlineStore::SapXepTheoGia(bool tangdan)
{
    std::sort(
        dssanpham.begin(),
        dssanpham.end(),
        [tangdan](const std::unique_ptr<Product>& a,
                  const std::unique_ptr<Product>& b)
        {
            if (tangdan)
                return a->GetGiaCuoi() < b->GetGiaCuoi();

            return a->GetGiaCuoi() > b->GetGiaCuoi();
        }
    );
}