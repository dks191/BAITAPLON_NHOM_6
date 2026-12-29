#include "Employee.h"
#include "../Triet/OnlineStore.h"
#include <iostream>
#include <iomanip>
#include "NhapLieu.h"

Employee::Employee() = default;

std::string Employee::GetRole() const
{
    return "Employee";
}

// ================= MENU NHAN VIEN =================

void Employee::Menu(OnlineStore& store)
{
    int chon;

    do
    {
        std::cout << "\n========== MENU NHAN VIEN ==========\n";
        std::cout << "1. Quan ly san pham\n";
        std::cout << "2. Tra cuu khach hang\n";
        std::cout << "3. Xem danh sach don hang\n";
        std::cout << "0. Dang xuat\n";
        std::cout << "====================================\n";
        std::cout << "Nhap lua chon: ";
        chon = NhapLuaChon();

        switch (chon)
        {
            case 1:
                MenuSanPham(store);
                break;

            case 2:
                MenuTraCuuKhachHang(store);
                break;

            case 3:
                MenuDonHang(store);
                break;

            case 0:
                return;

            default:
                std::cout << "Lua chon khong hop le!\n";
        }
    }
    while (chon != 0);
}

// ================= QUAN LY SAN PHAM =================

void Employee::MenuSanPham(OnlineStore& store)
{
    int chon;
    std::string maSP;

    do
    {
        std::cout << "\n========== QUAN LY SAN PHAM ==========\n";
        std::cout << "1. Xem danh sach san pham\n";
        std::cout << "2. Them san pham\n";
        std::cout << "3. Sua san pham\n";
        std::cout << "4. Xoa san pham\n";
        std::cout << "5. Tim kiem san pham\n";
        std::cout << "0. Quay lai\n";
        std::cout << "======================================\n";
        std::cout << "Nhap lua chon: ";
        chon = NhapLuaChon();

        switch (chon)
        {
            case 1:
                HienThiDanhSachSP(store);
                break;

            case 2:
                // ThemSanPham da tu in thong bao thanh cong
                if (!store.ThemSanPham())
                    std::cout << "Them san pham that bai!\n";

                break;

            case 3:
                store.SuaSanPham();
                break;

            case 4:
                store.XoaSanPham();
                break;

            case 5:
                MenuTimKiem(store);
                break;

            case 0:
                return;

            default:
                std::cout << "Lua chon khong hop le!\n";
        }
    }
    while (chon != 0);
}

// ================= TRA CUU KHACH HANG =================

void Employee::MenuTraCuuKhachHang(OnlineStore& store)
{
    int chon;
    std::string maKH;

    do
    {
        std::cout << "\n========== TRA CUU KHACH HANG ==========\n";
        std::cout << "1. Tim khach hang theo ma\n";
        std::cout << "2. Xem lich su mua hang\n";
        std::cout << "0. Quay lai\n";
        std::cout << "========================================\n";
        std::cout << "Nhap lua chon: ";
        chon = NhapLuaChon();

        switch (chon)
        {
            case 1:
            {
                std::cout << "Nhap ma khach hang: ";
                std::cin >> maKH;

                Customer* kh = store.TimKhachHang(maKH);

                if (kh == nullptr)
                {
                    std::cout << "Khong tim thay khach hang!\n";
                    break;
                }

                std::cout << "\n===== THONG TIN KHACH HANG =====\n";
                std::cout << "Ma KH: " << kh->GetMa() << '\n';
                std::cout << "Ho ten: " << kh->GetTen() << '\n';
                std::cout << "SDT: " << kh->GetSDT() << '\n';
                std::cout << "Dia chi: " << kh->GetDiaChi() << '\n';

                break;
            }

            case 2:
                std::cout << "Nhap ma khach hang: ";
                std::cin >> maKH;

                if (store.TimKhachHang(maKH) == nullptr)
                {
                    std::cout << "Khong tim thay khach hang!\n";
                    break;
                }

                std::cout << "\n===== LICH SU MUA HANG =====\n";

                if (!store.XemLichSuMuaHang(maKH, std::cout))
                    std::cout << "Khach hang chua co don hang nao!\n";

                break;

            case 0:
                return;

            default:
                std::cout << "Lua chon khong hop le!\n";
        }
    }
    while (chon != 0);
}

// ================= XEM DON HANG =================

void Employee::MenuDonHang(OnlineStore& store)
{
    std::cout << "\n========== DANH SACH DON HANG ==========\n";

    store.XemDanhSachDonHang(std::cout);
    
}

// ================= TIM KIEM SAN PHAM =================

void Employee::MenuTimKiem(const OnlineStore& store)
{
    std::string maSP;

    while (true)
    {
        std::cout << "\n========== TIM KIEM SAN PHAM ==========\n";
        std::cout << "Nhap ma san pham (0 de quay lai): ";
        std::cin >> maSP;
        XoaManHinh();

        if (maSP == "0")
            return;

        Product* sp = store.TimSanPhamTheoMa(maSP);

        if (sp == nullptr)
        {
            std::cout << "Khong tim thay san pham!\n";
            continue;
        }

        std::cout << "\n========== THONG TIN SAN PHAM ==========\n";

        sp->XuatThongTin(std::cout);

        std::cout << '\n';
    }
}

// ================= HIEN THI DANH SACH SAN PHAM =================

void Employee::HienThiDanhSachSP(OnlineStore& store)
{
    std::cout << "\n========== DANH SACH SAN PHAM ==========\n";

    std::cout << std::left
              << std::setw(10) << "Ma SP"
              << std::setw(25) << "Ten san pham"
              << std::setw(15) << "Gia"
              << "Ton kho\n";

    for (const auto& sp : store.GetDanhSachSP())
    {
        if (sp == nullptr)
            continue;

        std::cout << std::left
                  << std::setw(10) << sp->GetMaSP()
                  << std::setw(25) << sp->GetTenSP()
                  << std::setw(15) << sp->GetGia();

        if (sp->GetSoLuong() == 0)
            std::cout << "HET HANG\n";
        else
            std::cout << sp->GetSoLuong() << '\n';
    }
}