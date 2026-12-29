#include "Manager.h"
#include "../Triet/OnlineStore.h"
#include "../Son/Customer.h"
#include "../Son/Date.h"
#include "product.h"
#include <iostream>
#include <iomanip>
#include "../Son/NhapLieu.h"

Manager::Manager() = default;

std::string Manager::GetRole() const
{
    return "Manager";
}

// ================= MENU QUAN LY =================

void Manager::Menu(OnlineStore& store)
{
    int chon;

    do
    {
        std::cout << "\n========== MENU QUAN LY ==========\n";
        std::cout << "1. Quan ly san pham\n";
        std::cout << "2. Quan ly khach hang\n";
        std::cout << "3. Xem danh sach don hang\n";
        std::cout << "4. Nhap them hang\n";
        std::cout << "5. Thong ke va bao cao\n";
        std::cout << "0. Dang xuat\n";
        std::cout << "==================================\n";
        std::cout << "Nhap lua chon: ";
        chon = NhapLuaChon();

        switch (chon)
        {
            case 1:
                MenuSanPham(store);
                break;

            case 2:
                MenuKhachHang(store);
                break;

            case 3:
                MenuDonHang(store);
                break;

            case 4:
                MenuNhapHang(store);
                break;

            case 5:
                MenuThongKe(store);
                break;

            case 0:
                return;

            default:
                std::cout << "Lua chon khong hop le!\n";
        }
    }
    while (chon != 0);
}

// ================= QUAN LY KHACH HANG =================

void Manager::MenuKhachHang(OnlineStore& store)
{
    int chon;

    do
    {
        std::cout << "\n========== QUAN LY KHACH HANG ==========\n";
        std::cout << "1. Them khach hang\n";
        std::cout << "2. Tra cuu khach hang\n";
        std::cout << "0. Quay lai\n";
        std::cout << "========================================\n";
        std::cout << "Nhap lua chon: ";
        chon = NhapLuaChon();

        switch (chon)
        {
            case 1:
            {
                std::string maKH, ten, sdt, diachi;

                std::cout << "Nhap ma khach hang: ";
                std::cin >> maKH;

                if (store.TimKhachHang(maKH) != nullptr)
                {
                    std::cout << "Ma khach hang da ton tai!\n";
                    break;
                }

                std::cout << "Nhap ho ten: ";
                std::getline(std::cin >> std::ws, ten);

                std::cout << "Nhap so dien thoai: ";
                std::cin >> sdt;

                std::cout << "Nhap dia chi: ";
                std::getline(std::cin >> std::ws, diachi);

                try
                {
                    // Customer nem LoiDuLieu neu SDT khong hop le
                    Customer kh(maKH, ten, sdt, diachi);

                    if (store.ThemKhachHang(kh))
                        std::cout << "Them khach hang thanh cong!\n";
                    else
                        std::cout << "Them khach hang that bai!\n";
                }
                catch (const std::exception& e)
                {
                    std::cout << "Them khach hang that bai: " << e.what() << '\n';
                }

                break;
            }

            case 2:
                MenuTraCuuKhachHang(store);
                break;

            case 0:
                return;

            default:
                std::cout << "Lua chon khong hop le!\n";
        }
    }
    while (chon != 0);
}

// ================= NHAP THEM HANG =================

void Manager::MenuNhapHang(OnlineStore& store)
{
    std::string maSP;
    int soluong;

    std::cout << "\n========== NHAP THEM HANG ==========\n";

    HienThiDanhSachSP(store);

    std::cout << "\nNhap ma san pham (0 de quay lai): ";
    std::cin >> maSP;
    XoaManHinh();

    if (maSP == "0")
        return;

    Product* sp = store.TimSanPhamTheoMa(maSP);

    if (sp == nullptr)
    {
        std::cout << "San pham khong ton tai!\n";
        return;
    }

    std::cout << "\n========== THONG TIN SAN PHAM ==========\n";
    std::cout << "Ma san pham: " << sp->GetMaSP() << '\n';
    std::cout << "Ten san pham: " << sp->GetTenSP() << '\n';
    std::cout << "Ton kho hien tai: " << sp->GetSoLuong() << '\n';
    std::cout << "Ngay nhap: " << store.GetNgayHienTai() << '\n';

    std::cout << "Nhap so luong nhap: ";
    soluong = NhapSoNguyen();

    if (store.NhapThemHang(maSP, soluong, store.GetNgayHienTai()))
    {
        std::cout << "Nhap hang thanh cong!\n";
        std::cout << "Ton kho sau khi nhap: "
                  << sp->GetSoLuong() << '\n';
    }
    else
    {
        std::cout << "Nhap hang that bai!\n";
    }
}

// ================= THONG KE VA BAO CAO =================

void Manager::MenuThongKe(OnlineStore& store)
{
    int chon;

    do
    {
        std::cout << "\n========== THONG KE VA BAO CAO ==========\n";
        std::cout << "1. Doanh thu theo khoang thoi gian\n";
        std::cout << "2. Top san pham ban chay\n";
        std::cout << "3. Danh sach san pham sap het hang\n";
        std::cout << "4. Danh sach san pham het hang\n";
        std::cout << "5. Sap xep san pham theo gia tang dan\n";
        std::cout << "6. Sap xep san pham theo gia giam dan\n";
        std::cout << "0. Quay lai\n";
        std::cout << "=========================================\n";
        std::cout << "Nhap lua chon: ";
        chon = NhapLuaChon();

        switch (chon)
        {
            // Doanh thu theo khoang thoi gian
            case 1:
            {
                Date tuNgay, denNgay;

                std::cout << "Nhap tu ngay (dd/mm/yyyy): ";
                std::cin >> tuNgay;

                std::cout << "Nhap den ngay (dd/mm/yyyy): ";
                std::cin >> denNgay;

                if (denNgay < tuNgay)
                {
                    std::cout << "Khoang thoi gian khong hop le!\n";
                    break;
                }

                double doanhthu = store.DoanhThuTheoKhoangThoiGian(
                    tuNgay, denNgay
                );

                std::cout << "\n========== DOANH THU ==========\n";
                std::cout << "Tu ngay: " << tuNgay << '\n';
                std::cout << "Den ngay: " << denNgay << '\n';
                std::cout << "Tong doanh thu: "
                          << doanhthu << " VND\n";

                break;
            }

            // Top san pham ban chay
            case 2:
            {
                int n;

                std::cout << "Nhap so luong san pham top: ";
                n = NhapSoNguyen();

                auto ds = store.TopBanChay(n);

                if (ds.empty())
                {
                    std::cout << "Khong co du lieu!\n";
                    break;
                }

                std::cout << "\n========== TOP BAN CHAY ==========\n";

                std::cout << std::left
                          << std::setw(8) << "STT"
                          << std::setw(10) << "Ma SP"
                          << std::setw(25) << "Ten san pham"
                          << "So luong ban\n";

                int stt = 1;

                for (const auto& tmp : ds)
                {
                    Product* sp = store.TimSanPhamTheoMa(tmp.first);

                    std::cout << std::left
                              << std::setw(8) << stt++
                              << std::setw(10) << tmp.first;

                    if (sp != nullptr)
                        std::cout << std::setw(25) << sp->GetTenSP();
                    else
                        std::cout << std::setw(25) << "San pham da xoa";

                    std::cout << tmp.second << '\n';
                }

                break;
            }

            // San pham sap het hang
            case 3:
            {
                int nguong;

                std::cout << "Nhap nguong sap het hang: ";
                nguong = NhapSoNguyen();

                auto ds = store.SapHetHang(nguong);

                if (ds.empty())
                {
                    std::cout << "Khong co san pham sap het hang!\n";
                    break;
                }

                std::cout << "\n===== SAN PHAM SAP HET HANG =====\n";

                for (const auto& sp : ds)
                {
                    sp->XuatThongTin(std::cout);
                    std::cout << '\n';
                }

                break;
            }

            // San pham het hang
            case 4:
            {
                auto ds = store.SanPhamHetHang();

                if (ds.empty())
                {
                    std::cout << "Khong co san pham het hang!\n";
                    break;
                }

                std::cout << "\n===== SAN PHAM HET HANG =====\n";

                for (const auto& sp : ds)
                {
                    sp->XuatThongTin(std::cout);
                    std::cout << '\n';
                }

                break;
            }

            // Sap xep gia tang dan
            case 5:
                store.SapXepTheoGia(true);
                HienThiDanhSachSP(store);
                break;

            // Sap xep gia giam dan
            case 6:
                store.SapXepTheoGia(false);
                HienThiDanhSachSP(store);
                break;

            case 0:
                return;

            default:
                std::cout << "Lua chon khong hop le!\n";
        }
    }
    while (chon != 0);
}