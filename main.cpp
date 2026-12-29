// ============================================================
//  CHUONG TRINH QUAN LY CUA HANG THOI TRANG ONLINE - NHOM 6
//  Luong chay:
//    1. Nhap ngay hien tai (dd/mm/yyyy)
//    2. Doc du lieu tu cac file CSV
//    3. Chon loai nguoi dung: Khach hang / Nhan vien / Quan ly
//    4. Hien thi menu va chuc nang tuong ung voi tung loai nguoi dung
//    5. Luu du lieu khi ket thuc phien lam viec / thoat chuong trinh
//
//  Bien dich (dung tu thu muc goc cua project):
//    g++ -std=c++17 main.cpp Hoang/*.cpp Son/*.cpp Thong/*.cpp Triet/*.cpp -o bin/main.exe
//  Chay: bin\main.exe (chuong trinh tu tim thu muc Son/ chua cac file CSV)
// ============================================================

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <limits>
#include <cstdio>
#include <filesystem>

#include "Triet/OnlineStore.h"
#include "Son/Date.h"
#include "Son/NgoaiLe.h"
#include "Son/User.h"
#include "Son/Customer.h"
#include "Son/Employee.h"
#include "Hoang/Manager.h"
#include "Son/NhapLieu.h"   // XoaManHinh()

namespace fs = std::filesystem;

// ======================= HAM TIEN ICH NHAP LIEU =======================

// Xoa phan con lai cua dong nhap hien tai
void XoaBoDem()
{
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Nhap mot so nguyen an toan (nhap sai thi nhap lai).
// Tra ve false neu het du lieu vao (EOF).
bool NhapSoNguyen(const std::string& thongBao, int& kq)
{
    while (true)
    {
        std::cout << thongBao;

        if (std::cin >> kq)
        {
            XoaBoDem();
            return true;
        }

        if (std::cin.eof())
            return false;

        std::cin.clear();
        XoaBoDem();
        std::cout << "Vui long nhap mot so nguyen!\n";
    }
}

// Nhap mot dong chu (bo qua khoang trang dau dong).
// Tra ve false neu het du lieu vao (EOF).
bool NhapChuoi(const std::string& thongBao, std::string& kq)
{
    std::cout << thongBao;
    std::cin >> std::ws;              // Bỏ \n và khoảng trắng thừa
    if (std::getline(std::cin, kq))   // Đọc cả dòng vào kq
        return true;                  // Nhập thành công
    return false;                     // Lỗi hoặc hết dữ liệu (EOF)
}

// Kiem tra chuoi co dung dinh dang dd/mm/yyyy (chi gom so va dung 2 dau '/')
bool DungDinhDangNgay(const std::string& s)
{
    int soDauGach = 0;

    for (char c : s)
    {
        if (c == '/')
            soDauGach++;
        else if (c < '0' || c > '9')
            return false;
    }

    return soDauGach == 2 && s.front() != '/' && s.back() != '/';
}

// Nhap ngay theo dinh dang dd/mm/yyyy, nhap sai thi nhap lai.
// Tra ve false neu het du lieu vao (EOF).
bool NhapNgay(const std::string& thongBao, Date& kq)
{
    std::string s;

    while (true)
    {
        if (!NhapChuoi(thongBao, s))
            return false;

        if (!DungDinhDangNgay(s))
        {
            std::cout << "Sai dinh dang! Vui long nhap theo dang dd/mm/yyyy.\n";
            continue;
        }

        try
        {
            kq = Date(s);   // Date(std::string&) se nem LoiDuLieu neu ngay khong ton tai
            return true;
        }
        catch (const std::exception&)
        {
            std::cout << "Ngay khong hop le! Vui long nhap lai.\n";
        }
    }
}

// Chuoi dung de luu CSV khong duoc chua dau ','
bool HopLeCSV(const std::string& s)
{
    return !s.empty() && s.find(',') == std::string::npos;
}

// ======================= DU LIEU =======================

// Tim thu muc chua cac file CSV (SanPham.csv, KhachHang.csv, ...) va
// chuyen thu muc lam viec den do, vi OnlineStore doc/ghi file theo ten tuong doi.
bool ChuyenDenThuMucDuLieu(const char* duongDanExe)
{
    std::vector<fs::path> dsThuMuc = { fs::path("."), fs::path("Son"), fs::path("..") / "Son" };

    std::error_code ec;
    fs::path thuMucExe = fs::absolute(fs::path(duongDanExe), ec).parent_path();
    if (!ec)
    {
        dsThuMuc.push_back(thuMucExe);
        dsThuMuc.push_back(thuMucExe / "Son");
        dsThuMuc.push_back(thuMucExe / ".." / "Son");
    }

    for (const fs::path& p : dsThuMuc)
    {
        if (fs::exists(p / "SanPham.csv", ec))
        {
            fs::current_path(p, ec);
            if (!ec)
                return true;
        }
    }

    return false;
}

void DocDuLieu(OnlineStore& store)
{
    try
    {
        store.DocDuLieu();
        std::cout << "Doc du lieu thanh cong!\n";
    }
    catch (const std::exception& e)
    {
        std::cout << "[CANH BAO] Khong doc duoc du lieu: " << e.what() << '\n';
        std::cout << "Chuong trinh se chay voi du lieu hien co.\n";
    }
}

void LuuDuLieu(const OnlineStore& store)
{
    try
    {
        store.LuuDuLieu();
        std::cout << "Da luu du lieu.\n";
    }
    catch (const std::exception& e)
    {
        std::cout << "[LOI] Khong luu duoc du lieu: " << e.what() << '\n';
    }
}

// ======================= KHACH HANG =======================

// Sinh ma khach hang moi chua ton tai: KH01, KH02, ...
std::string SinhMaKhachHang(OnlineStore& store)
{
    for (int i = 1; ; i++)
    {
        char buf[16];
        std::snprintf(buf, sizeof(buf), "KH%02d", i);

        if (store.TimKhachHang(buf) == nullptr)
            return buf;
    }
}

// Dang ky khach hang moi. Tra ve con tro toi khach hang vua tao (nullptr neu that bai).
Customer* DangKyKhachHang(OnlineStore& store)
{
    std::string ten, sdt, diachi;
    std::string ma = SinhMaKhachHang(store);

    std::cout << "\n=========== DANG KY KHACH HANG ===========\n";
    std::cout << "Ma khach hang cua ban: " << ma << '\n';

    if (!NhapChuoi("Nhap ho ten: ", ten)) return nullptr;
    if (!NhapChuoi("Nhap so dien thoai (10 so, bat dau bang 0): ", sdt)) return nullptr;
    if (!NhapChuoi("Nhap dia chi: ", diachi)) return nullptr;

    if (!HopLeCSV(ten) || !HopLeCSV(sdt) || !HopLeCSV(diachi))
    {
        std::cout << "Thong tin khong duoc de trong va khong duoc chua dau ','!\n";
        return nullptr;
    }

    try
    {
        Customer kh(ma, ten, sdt, diachi);   // nem LoiDuLieu neu SDT khong du 10 ky tu

        if (!store.ThemKhachHang(kh))
        {
            std::cout << "Dang ky that bai! So dien thoai khong hop le.\n";
            return nullptr;
        }
    }
    catch (const std::exception& e)
    {
        std::cout << "Dang ky that bai: " << e.what() << '\n';
        return nullptr;
    }

    std::cout << "Dang ky thanh cong! Hay ghi nho ma khach hang: " << ma << '\n';
    return store.TimKhachHang(ma);
}

// Phien lam viec cua khach hang: dang nhap bang ma hoac dang ky moi
void PhienKhachHang(OnlineStore& store)
{
    int chon;

    while (true)
    {
        std::cout << "\n============== KHACH HANG ==============\n";
        std::cout << "1. Dang nhap bang ma khach hang\n";
        std::cout << "2. Dang ky khach hang moi\n";
        std::cout << "0. Quay lai\n";
        std::cout << "========================================\n";

        if (!NhapSoNguyen("Nhap lua chon: ", chon))
            return;
        XoaManHinh();

        Customer* kh = nullptr;

        switch (chon)
        {
            case 1:
            {
                std::string ma;
                if (!NhapChuoi("Nhap ma khach hang: ", ma))
                    return;

                kh = store.TimKhachHang(ma);
                XoaManHinh();
                if (kh == nullptr)
                    std::cout << "Khong tim thay khach hang co ma " << ma << "!\n";
                break;
            }

            case 2:
                kh = DangKyKhachHang(store);
                break;

            case 0:
                return;

            default:
                std::cout << "Lua chon khong hop le!\n";
                continue;
        }

        if (kh != nullptr)
        {
            std::cout << "\nXin chao " << kh->GetTen() << " (" << kh->GetMa() << ")!\n";
            User* nguoiDung = kh;      // goi menu thong qua lop co so (da hinh)
            nguoiDung->Menu(store);
            return;
        }
    }
}

// ======================= NHAN VIEN / QUAN LY =======================

void PhienNhanVien(OnlineStore& store)
{
    Employee nv;
    User* nguoiDung = &nv;
    std::cout << "\nDang nhap voi vai tro: " << nguoiDung->GetRole() << '\n';
    nguoiDung->Menu(store);
}

void PhienQuanLy(OnlineStore& store)
{
    Manager ql;
    User* nguoiDung = &ql;
    std::cout << "\nDang nhap voi vai tro: " << nguoiDung->GetRole() << '\n';
    nguoiDung->Menu(store);
}

// ======================= MENU CHINH =======================

void InMenuChinh(const OnlineStore& store)
{
    std::cout << "\n=========================================\n";
    std::cout << "     CUA HANG THOI TRANG ONLINE - NHOM 6  \n";
    std::cout << "     Ngay hien tai: " << store.GetNgayHienTai() << '\n';
    std::cout << "=========================================\n";
    std::cout << "Ban la:\n";
    std::cout << "1. Khach hang\n";
    std::cout << "2. Nhan vien\n";
    std::cout << "3. Quan ly\n";
    std::cout << "4. Doi ngay hien tai\n";
    std::cout << "0. Thoat chuong trinh\n";
    std::cout << "=========================================\n";
}

int main(int argc, char* argv[])
{
    (void)argc;
    std::cout << std::fixed << std::setprecision(0);   // in tien dang 1250000 thay vi 1.25e+06

    std::cout << "=========================================\n";
    std::cout << "   CHAO MUNG DEN CUA HANG THOI TRANG ONLINE\n";
    std::cout << "=========================================\n";

    // ---------- 1. Nhap ngay hien tai ----------
    Date homNay;
    if (!NhapNgay("Nhap ngay hien tai (dd/mm/yyyy): ", homNay))
        return 0;

    OnlineStore store;
    store.SetNgayHienTai(homNay);
    XoaManHinh();

    // ---------- 2. Doc du lieu ----------
    if (!ChuyenDenThuMucDuLieu(argv[0]))
        std::cout << "[CANH BAO] Khong tim thay thu muc chua file du lieu (SanPham.csv).\n";

    DocDuLieu(store);

    // ---------- 3. Chon loai nguoi dung ----------
    int chon;
    while (true)
    {
        InMenuChinh(store);

        if (!NhapSoNguyen("Nhap lua chon: ", chon))
            chon = 0;   // het du lieu vao -> thoat
        XoaManHinh();

        switch (chon)
        {
            case 1:
                PhienKhachHang(store);
                LuuDuLieu(store);
                break;

            case 2:
                PhienNhanVien(store);
                LuuDuLieu(store);
                break;

            case 3:
                PhienQuanLy(store);
                LuuDuLieu(store);
                break;

            case 4:
            {
                Date ngayMoi;
                if (NhapNgay("Nhap ngay hien tai moi (dd/mm/yyyy): ", ngayMoi))
                {
                    store.SetNgayHienTai(ngayMoi);
                    std::cout << "Da doi ngay hien tai thanh " << ngayMoi << '\n';
                }
                break;
            }

            case 0:
                LuuDuLieu(store);
                std::cout << "Cam on ban da su dung chuong trinh. Tam biet!\n";
                std::cout << "Nhan Enter de dong cua so...";
                std::cin.get();   // giu cua so console khi chay bang F5
                return 0;

            default:
                std::cout << "Lua chon khong hop le!\n";
        }
    }
}
