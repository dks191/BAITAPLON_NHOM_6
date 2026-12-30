#include "OnlineStore.h"
#include "FileManager.h"
#include "NgoaiLe.h"
#include "NhapLieu.h"
#include "accessory.h"
#include "clothes.h"
#include "shoes.h"
#include <algorithm>
#include <iomanip>
#include <map>

void OnlineStore::SetNgayHienTai(const Date& ngay)
{
    ngayHienTai = ngay;
}

const Date& OnlineStore::GetNgayHienTai() const
{
    return ngayHienTai;
}

const std::vector<std::unique_ptr<Product>>& OnlineStore::GetDanhSachSP() const
{
    return dssanpham;
}

void OnlineStore::DocDuLieu()
{
    FileManager fm;
    dssanpham = fm.DocSanPham("data/SanPham.csv");
    dskhachhang = fm.DocKhachHang("data/KhachHang.csv");
    dsdonhang = fm.DocDonHang("data/DonHang.csv", "data/ChiTietDonHang.csv");
}

void OnlineStore::LuuDuLieu() const
{
    FileManager fm;
    if (!fm.LuuSanPham(dssanpham, "data/SanPham.csv"))
    {
        throw LoiFile("Khong luu duoc danh sach san pham!");
    }
    if (!fm.LuuKhachHang(dskhachhang, "data/KhachHang.csv"))
    {
        throw LoiFile("Khong luu duoc danh sach khach hang!");
    }
    if (!fm.LuuDonHang(dsdonhang, "data/DonHang.csv", "data/ChiTietDonHang.csv"))
    {
        throw LoiFile("Khong luu duoc danh sach don hang!");
    }
}

Customer* OnlineStore::TimKhachHang(const std::string& ma)
{
    for (Customer& kh : dskhachhang)
    {
        if (kh.GetMa() == ma)
        {
            return &kh;
        }
    }
    return nullptr;
}

Product* OnlineStore::TimSanPhamTheoMa(const std::string& ma) const
{
    for (const auto& sp : dssanpham)
    {
        if (sp->GetMaSP() == ma)
        {
            return sp.get();
        }
    }
    return nullptr;
}

void OnlineStore::InDanhSachSP(std::ostream& out) const
{
    out << "\n================ DANH SACH SAN PHAM ================\n";
    out << std::left
        << std::setw(8)  << "Ma SP"
        << std::setw(24) << "Ten san pham"
        << std::setw(12) << "The loai"
        << std::setw(12) << "Gia"
        << "Ton kho\n";
    out << "----------------------------------------------------\n";

    for (const auto& sp : dssanpham)
    {
        out << std::left
            << std::setw(8)  << sp->GetMaSP()
            << std::setw(24) << sp->GetTenSP()
            << std::setw(12) << sp->GetTheLoai()
            << std::setw(12) << sp->GetGiaCuoi();

        if (sp->GetSoLuong() == 0)
        {
            out << "HET HANG\n";
        }
        else
        {
            out << sp->GetSoLuong() << '\n';
        }
    }
}

// Tao don hang theo nguyen tac an toan ngoai le (Strong Exception Safety):
// Kiem tra tat ca san pham va ton kho truoc. Neu co loi se nem ngoai le
// va KHONG lam thay doi ton kho cua bat ky san pham nao.
Order* OnlineStore::TaoDonHang(const std::string& maKH, const std::vector<std::pair<std::string, int>>& dsMua, const Date& homnay)
{
    if (TimKhachHang(maKH) == nullptr)
    {
        throw LoiDuLieu("Khach hang khong ton tai!");
    }
    if (dsMua.empty())
    {
        throw LoiDuLieu("Danh sach mua trong!");
    }

    // Buoc 1: Gom so luong neu khach chon trung ma san pham nhieu lan
    std::map<std::string, int> tongTheoMa;
    for (const auto& item : dsMua)
    {
        std::string maSP = item.first;
        int soLuong = item.second;
        if (soLuong <= 0)
        {
            throw LoiDuLieu("So luong mua phai lon hon 0!");
        }
        tongTheoMa[maSP] += soLuong;
    }

    // Buoc 2: Kiem tra ton tai va du ton kho cho tat ca san pham
    std::vector<std::pair<Product*, int>> dsHopLe;
    std::vector<OrderItem> dsChiTiet;

    for (const auto& item : tongTheoMa)
    {
        std::string maSP = item.first;
        int soLuong = item.second;

        Product* sp = TimSanPhamTheoMa(maSP);
        if (sp == nullptr)
        {
            throw LoiDuLieu("San pham khong ton tai: " + maSP);
        }
        if (soLuong > sp->GetSoLuong())
        {
            throw LoiTonKho("Khong du ton kho cho san pham: " + sp->GetTenSP());
        }

        dsHopLe.push_back(std::make_pair(sp, soLuong));
        OrderItem chiTiet(sp->GetMaSP(), sp->GetTenSP(), soLuong, sp->GetGiaCuoi());
        dsChiTiet.push_back(chiTiet);
    }

    // Buoc 3: Sinh ma don hang moi khong trung (DH001, DH002, ...)
    std::string maDH;
    std::size_t stt = dsdonhang.size() + 1;
    while (true)
    {
        if (stt < 10)
        {
            maDH = "DH00" + std::to_string(stt);
        }
        else if (stt < 100)
        {
            maDH = "DH0" + std::to_string(stt);
        }
        else
        {
            maDH = "DH" + std::to_string(stt);
        }

        bool biTrung = false;
        for (const Order& dh : dsdonhang)
        {
            if (dh.GetMa() == maDH)
            {
                biTrung = true;
                break;
            }
        }
        if (!biTrung)
        {
            break;
        }
        stt++;
    }

    // Buoc 4: Luu don hang va tru ton kho (luc nay chac chan khong loi)
    Order donMoi(maDH, maKH, dsChiTiet, homnay);
    dsdonhang.push_back(donMoi);

    for (const auto& item : dsHopLe)
    {
        Product* sp = item.first;
        int soLuong = item.second;
        sp->SetSoLuong(sp->GetSoLuong() - soLuong);
    }

    return &dsdonhang.back();
}

bool OnlineStore::XemLichSuMuaHang(const std::string& maKH, std::ostream& out) const
{
    bool timThay = false;
    for (const Order& dh : dsdonhang)
    {
        if (dh.GetMaKH() == maKH)
        {
            out << dh << "\n\n";
            timThay = true;
        }
    }
    return timThay;
}

bool OnlineStore::ThemSanPham()
{
    std::cout << "1. Quan ao\n";
    std::cout << "2. Giay\n";
    std::cout << "3. Phu kien\n";
    std::cout << "Nhap loai san pham: ";
    int chon = NhapLuaChon();

    std::unique_ptr<Product> sp;
    if (chon == 1)
    {
        sp = std::make_unique<Clothes>();
    }
    else if (chon == 2)
    {
        sp = std::make_unique<Shoes>();
    }
    else if (chon == 3)
    {
        sp = std::make_unique<Accessory>();
    }
    else
    {
        std::cout << "Lua chon khong hop le!\n";
        return false;
    }

    sp->NhapThongTin(std::cin);

    if (!HopLeCSV(sp->GetMaSP()) || !HopLeCSV(sp->GetTenSP()))
    {
        std::cout << "Ma hoac ten san pham khong hop le!\n";
        return false;
    }
    if (TimSanPhamTheoMa(sp->GetMaSP()) != nullptr)
    {
        std::cout << "Ma san pham da ton tai!\n";
        return false;
    }

    dssanpham.push_back(std::move(sp));
    std::cout << "Them san pham thanh cong!\n";
    return true;
}

bool OnlineStore::SuaSanPham()
{
    std::string ma = NhapChuoi("Nhap ma san pham can sua: ");

    Product* sp = TimSanPhamTheoMa(ma);
    if (sp == nullptr)
    {
        std::cout << "San pham khong ton tai!\n";
        return false;
    }

    sp->XuatThongTin(std::cout);

    std::string chatLieuMoi = NhapChuoi("\n\nNhap chat lieu moi: ");

    std::cout << "Nhap gia moi: ";
    double giaMoi = NhapSoThuc();

    try
    {
        sp->SetChatLieu(chatLieuMoi);
        sp->SetGia(giaMoi);
        std::cout << "Sua san pham thanh cong!\n";
        return true;
    }
    catch (const std::exception& e)
    {
        std::cout << "Loi: " << e.what() << '\n';
        return false;
    }
}

bool OnlineStore::XoaSanPham()
{
    std::string ma = NhapChuoi("Nhap ma san pham can xoa: ");

    for (std::size_t i = 0; i < dssanpham.size(); i++)
    {
        if (dssanpham[i]->GetMaSP() == ma)
        {
            dssanpham.erase(dssanpham.begin() + static_cast<std::ptrdiff_t>(i));
            std::cout << "Xoa san pham thanh cong!\n";
            return true;
        }
    }

    std::cout << "San pham khong ton tai!\n";
    return false;
}

bool OnlineStore::NhapThemHang(const std::string& maSP, int soLuongNhap)
{
    if (soLuongNhap <= 0)
    {
        return false;
    }
    Product* sp = TimSanPhamTheoMa(maSP);
    if (sp == nullptr)
    {
        return false;
    }
    sp->SetSoLuong(sp->GetSoLuong() + soLuongNhap);
    return true;
}

void OnlineStore::XemDanhSachDonHang(std::ostream& out) const
{
    if (dsdonhang.empty())
    {
        out << "Danh sach don hang trong!\n";
        return;
    }
    for (const Order& dh : dsdonhang)
    {
        out << dh << "\n\n";
    }
}

bool OnlineStore::ThemKhachHang(const Customer& kh)
{
    if (kh.GetMa().empty())
    {
        return false;
    }
    if (TimKhachHang(kh.GetMa()) != nullptr)
    {
        return false;
    }
    if (!kh.KiemTraSDT())
    {
        return false;
    }
    dskhachhang.push_back(kh);
    return true;
}

bool OnlineStore::XemThongTinKhachHang(const std::string& ma, std::ostream& out) const
{
    for (const Customer& kh : dskhachhang)
    {
        if (kh.GetMa() == ma)
        {
            out << "Ma khach hang : " << kh.GetMa() << '\n';
            out << "Ten khach hang: " << kh.GetTen() << '\n';
            out << "So dien thoai : " << kh.GetSDT() << '\n';
            out << "Dia chi       : " << kh.GetDiaChi() << '\n';
            return true;
        }
    }
    return false;
}

double OnlineStore::DoanhThuTheoKhoangThoiGian(const Date& tuNgay, const Date& denNgay) const
{
    if (!tuNgay.hople() || !denNgay.hople())
    {
        return 0;
    }
    if (denNgay < tuNgay)
    {
        return 0;
    }

    double tongDoanhThu = 0;
    for (const Order& dh : dsdonhang)
    {
        Date ngayDon = dh.GetNgay();
        if (tuNgay <= ngayDon && ngayDon <= denNgay)
        {
            tongDoanhThu += dh.TinhTongTien();
        }
    }
    return tongDoanhThu;
}

std::vector<std::pair<std::string, int>> OnlineStore::TopBanChay(int n) const
{
    if (n <= 0)
    {
        return {};
    }

    // Dung std::map de cong don so luong ban theo ma san pham
    std::map<std::string, int> thongKe;
    for (const Order& dh : dsdonhang)
    {
        for (const OrderItem& ct : dh.GetDanhSachChiTiet())
        {
            thongKe[ct.GetMaSP()] += ct.GetSoLuong();
        }
    }

    // Chuyen sang vector de sap xep giam dan bang std::sort
    std::vector<std::pair<std::string, int>> ketQua;
    for (const auto& item : thongKe)
    {
        ketQua.push_back(item);
    }

    std::sort(
        ketQua.begin(),
        ketQua.end(),
        [](const std::pair<std::string, int>& a, const std::pair<std::string, int>& b)
        {
            if (a.second == b.second)
            {
                return a.first < b.first;
            }
            return a.second > b.second;
        }
    );

    if (ketQua.size() > static_cast<std::size_t>(n))
    {
        ketQua.resize(static_cast<std::size_t>(n));
    }
    return ketQua;
}

std::vector<Product*> OnlineStore::SapHetHang(int nguong) const
{
    std::vector<Product*> ketQua;
    if (nguong <= 0)
    {
        return ketQua;
    }
    for (const auto& sp : dssanpham)
    {
        if (sp->GetSoLuong() > 0 && sp->GetSoLuong() <= nguong)
        {
            ketQua.push_back(sp.get());
        }
    }
    return ketQua;
}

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

void OnlineStore::SapXepTheoGia(bool tangdan)
{
    std::sort(
        dssanpham.begin(),
        dssanpham.end(),
        [tangdan](const std::unique_ptr<Product>& a, const std::unique_ptr<Product>& b)
        {
            if (tangdan)
            {
                return a->GetGiaCuoi() < b->GetGiaCuoi();
            }
            else
            {
                return a->GetGiaCuoi() > b->GetGiaCuoi();
            }
        }
    );
}
