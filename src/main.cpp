// ============================================================
//  CHUONG TRINH QUAN LY CUA HANG THOI TRANG ONLINE - NHOM 6
//  Bien dich: g++ -std=c++17 -Wall -Wextra src/*.cpp -o bin/main.exe
//  Chay     : bin\main.exe  (du lieu trong thu muc data/)
// ============================================================

#include <iomanip>
#include <iostream>
#include <string>

#include "Customer.h"
#include "Date.h"
#include "Manager.h"
#include "NhapLieu.h"
#include "OnlineStore.h"
#include "User.h"

// Sinh ma khach hang moi chua ton tai: KH01, KH02, ...
std::string SinhMaKhachHang(OnlineStore& store)
{
    int i = 1;
    while (true)
    {
        std::string ma;
        if (i < 10)
        {
            ma = "KH0" + std::to_string(i);
        }
        else
        {
            ma = "KH" + std::to_string(i);
        }

        if (store.TimKhachHang(ma) == nullptr)
        {
            return ma;
        }
        i++;
    }
}

// Dang ky khach hang moi
Customer* DangKyKhachHang(OnlineStore& store)
{
    std::string ma = SinhMaKhachHang(store);

    std::cout << "\n=========== DANG KY KHACH HANG ===========\n";
    std::cout << "Ma khach hang cua ban: " << ma << '\n';

    std::string ten = NhapChuoi("Ho ten: ");
    std::string sdt = NhapChuoi("So dien thoai (10 so, bat dau bang 0): ");
    std::string diachi = NhapChuoi("Dia chi: ");

    if (!HopLeCSV(ten) || !HopLeCSV(diachi))
    {
        std::cout << "Thong tin khong duoc rong va khong duoc chua dau ','!\n";
        return nullptr;
    }

    try
    {
        Customer kh(ma, ten, sdt, diachi);
        if (!store.ThemKhachHang(kh))
        {
            std::cout << "Dang ky that bai!\n";
            return nullptr;
        }
        std::cout << "Dang ky thanh cong! Hay ghi nho ma khach hang: " << ma << '\n';
        return store.TimKhachHang(ma);
    }
    catch (const std::exception& e)
    {
        std::cout << "Dang ky that bai: " << e.what() << '\n';
        return nullptr;
    }
}

// Phien lam viec cua khach hang: dang nhap hoac dang ky
void PhienKhachHang(OnlineStore& store)
{
    while (true)
    {
        std::cout << "\n============== KHACH HANG ==============\n";
        std::cout << "1. Dang nhap bang ma khach hang\n";
        std::cout << "2. Dang ky khach hang moi\n";
        std::cout << "0. Quay lai\n";
        std::cout << "Nhap lua chon: ";

        int chon = NhapLuaChon();
        Customer* kh = nullptr;

        if (chon == 0)
        {
            return;
        }
        else if (chon == 1)
        {
            std::string ma = NhapChuoi("Nhap ma khach hang: ");
            XoaManHinh();

            kh = store.TimKhachHang(ma);
            if (kh == nullptr)
            {
                std::cout << "Khong tim thay khach hang " << ma << "!\n";
            }
        }
        else if (chon == 2)
        {
            kh = DangKyKhachHang(store);
        }
        else
        {
            std::cout << "Lua chon khong hop le!\n";
        }

        if (kh != nullptr)
        {
            // Goi menu thong qua con tro lop co so User* (da hinh)
            User* nguoiDung = kh;
            nguoiDung->Menu(store);
            return;
        }
    }
}

// Luu du lieu va bat ngoai le neu ghi file loi
void LuuAnToan(const OnlineStore& store)
{
    try
    {
        store.LuuDuLieu();
        std::cout << "Da luu du lieu.\n";
    }
    catch (const std::exception& e)
    {
        std::cout << "[LOI] " << e.what() << '\n';
    }
}

int main()
{
    // Hien thi gia tien dang so nguyen (vd 250000 thay vi 2.5e+05)
    std::cout << std::fixed << std::setprecision(0);

    std::cout << "=========================================\n";
    std::cout << "   CHAO MUNG DEN CUA HANG THOI TRANG     \n";
    std::cout << "=========================================\n";

    // Buoc 1: Nhap ngay hien tai
    Date homNay = NhapNgay("Nhap ngay hien tai (dd/mm/yyyy): ");
    XoaManHinh();

    OnlineStore store;
    store.SetNgayHienTai(homNay);

    // Buoc 2: Doc du lieu tu cac file CSV trong thu muc data/
    try
    {
        store.DocDuLieu();
        std::cout << "Doc du lieu thanh cong!\n";
    }
    catch (const std::exception& e)
    {
        std::cout << "[CANH BAO] " << e.what() << '\n';
    }

    // Buoc 3: Chon loai nguoi dung va goi menu tuong ung
    while (true)
    {
        std::cout << "\n=========================================\n";
        std::cout << "     CUA HANG THOI TRANG ONLINE - NHOM 6 \n";
        std::cout << "     Ngay hien tai: " << store.GetNgayHienTai() << '\n';
        std::cout << "=========================================\n";
        std::cout << "1. Khach hang\n";
        std::cout << "2. Quan ly\n";
        std::cout << "3. Doi ngay hien tai\n";
        std::cout << "0. Thoat chuong trinh\n";
        std::cout << "Nhap lua chon: ";

        int chon = NhapLuaChon();

        switch (chon)
        {
            case 1:
                PhienKhachHang(store);
                LuuAnToan(store);
                break;

            case 2:
            {
                Manager ql;
                User* nguoiDung = &ql;
                nguoiDung->Menu(store);
                LuuAnToan(store);
                break;
            }

            case 3:
            {
                Date ngayMoi = NhapNgay("Nhap ngay hien tai moi (dd/mm/yyyy): ");
                store.SetNgayHienTai(ngayMoi);
                std::cout << "Da doi ngay thanh " << ngayMoi << '\n';
                break;
            }

            case 0:
                LuuAnToan(store);
                std::cout << "Cam on ban da su dung chuong trinh. Tam biet!\n";
                std::cout << "Nhan Enter de dong cua so...";
                std::cin.get();
                return 0;

            default:
                std::cout << "Lua chon khong hop le!\n";
                break;
        }
    }
}
