#include "Manager.h"
#include "Customer.h"
#include "Date.h"
#include "NhapLieu.h"
#include "OnlineStore.h"
#include "product.h"
#include <iomanip>
#include <iostream>

Manager::Manager() : User("QL01", "Quan ly") {}

std::string Manager::GetRole() const
{
    return "Manager";
}

void Manager::Menu(OnlineStore& store)
{
    int chon = -1;
    while (chon != 0)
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
                std::cout << "\n========== DANH SACH DON HANG ==========\n";
                store.XemDanhSachDonHang(std::cout);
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
                break;
        }
    }
}

void Manager::MenuSanPham(OnlineStore& store)
{
    int chon = -1;
    while (chon != 0)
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
                store.InDanhSachSP(std::cout);
                break;

            case 2:
                store.ThemSanPham();
                break;

            case 3:
                store.SuaSanPham();
                break;

            case 4:
                store.XoaSanPham();
                break;

            case 5:
            {
                std::string maSP = NhapChuoi("Nhap ma san pham: ");
                XoaManHinh();

                Product* sp = store.TimSanPhamTheoMa(maSP);
                if (sp == nullptr)
                {
                    std::cout << "Khong tim thay san pham!\n";
                }
                else
                {
                    sp->XuatThongTin(std::cout);
                    std::cout << '\n';
                }
                break;
            }

            case 0:
                return;

            default:
                std::cout << "Lua chon khong hop le!\n";
                break;
        }
    }
}

void Manager::MenuKhachHang(OnlineStore& store)
{
    int chon = -1;
    while (chon != 0)
    {
        std::cout << "\n========== QUAN LY KHACH HANG ==========\n";
        std::cout << "1. Them khach hang\n";
        std::cout << "2. Tra cuu khach hang\n";
        std::cout << "3. Xem lich su mua hang cua KH\n";
        std::cout << "0. Quay lai\n";
        std::cout << "========================================\n";
        std::cout << "Nhap lua chon: ";
        chon = NhapLuaChon();

        switch (chon)
        {
            case 1:
            {
                std::string maKH = NhapChuoi("Ma khach hang: ");
                if (store.TimKhachHang(maKH) != nullptr)
                {
                    std::cout << "Ma khach hang da ton tai!\n";
                    break;
                }
                std::string ten = NhapChuoi("Ho ten: ");
                std::string sdt = NhapChuoi("So dien thoai (10 so): ");
                std::string diachi = NhapChuoi("Dia chi: ");
                if (!HopLeCSV(maKH) || !HopLeCSV(ten) || !HopLeCSV(diachi))
                {
                    std::cout << "Thong tin khong duoc rong va khong chua dau ','!\n";
                    break;
                }

                try
                {
                    Customer kh(maKH, ten, sdt, diachi);
                    if (store.ThemKhachHang(kh))
                    {
                        std::cout << "Them khach hang thanh cong!\n";
                    }
                    else
                    {
                        std::cout << "Them khach hang that bai!\n";
                    }
                }
                catch (const std::exception& e)
                {
                    std::cout << "Them khach hang that bai: " << e.what() << '\n';
                }
                break;
            }

            case 2:
            {
                std::string maKH = NhapChuoi("Nhap ma khach hang: ");
                if (!store.XemThongTinKhachHang(maKH, std::cout))
                {
                    std::cout << "Khong tim thay khach hang!\n";
                }
                break;
            }

            case 3:
            {
                std::string maKH = NhapChuoi("Nhap ma khach hang: ");
                if (store.TimKhachHang(maKH) == nullptr)
                {
                    std::cout << "Khong tim thay khach hang!\n";
                    break;
                }
                std::cout << "\n===== LICH SU MUA HANG =====\n";
                if (!store.XemLichSuMuaHang(maKH, std::cout))
                {
                    std::cout << "Khach hang chua co don hang nao!\n";
                }
                break;
            }

            case 0:
                return;

            default:
                std::cout << "Lua chon khong hop le!\n";
                break;
        }
    }
}

void Manager::MenuNhapHang(OnlineStore& store)
{
    store.InDanhSachSP(std::cout);

    std::string maSP = NhapChuoi("\nNhap ma san pham can nhap them (0 de quay lai): ");
    XoaManHinh();

    if (maSP == "0")
    {
        return;
    }

    Product* sp = store.TimSanPhamTheoMa(maSP);
    if (sp == nullptr)
    {
        std::cout << "San pham khong ton tai!\n";
        return;
    }

    std::cout << "San pham: " << sp->GetTenSP() << '\n';
    std::cout << "Ton kho hien tai: " << sp->GetSoLuong() << '\n';
    std::cout << "Nhap so luong nhap them: ";
    int soLuong = NhapSoNguyen();

    if (store.NhapThemHang(maSP, soLuong))
    {
        std::cout << "Nhap hang thanh cong! Ton kho moi: " << sp->GetSoLuong() << '\n';
    }
    else
    {
        std::cout << "So luong nhap phai lon hon 0!\n";
    }
}

void Manager::MenuThongKe(OnlineStore& store)
{
    int chon = -1;
    while (chon != 0)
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
            case 1:
            {
                Date tuNgay = NhapNgay("Tu ngay (dd/mm/yyyy): ");
                Date denNgay = NhapNgay("Den ngay (dd/mm/yyyy): ");
                if (denNgay < tuNgay)
                {
                    std::cout << "Khoang thoi gian khong hop le!\n";
                    break;
                }
                double doanhThu = store.DoanhThuTheoKhoangThoiGian(tuNgay, denNgay);
                std::cout << "\nDoanh thu (" << tuNgay << " -> " << denNgay << "): "
                          << doanhThu << " VND\n";
                break;
            }

            case 2:
            {
                std::cout << "Nhap so luong san pham top: ";
                int n = NhapSoNguyen();

                std::vector<std::pair<std::string, int>> dsTop = store.TopBanChay(n);
                if (dsTop.empty())
                {
                    std::cout << "Khong co du lieu!\n";
                    break;
                }

                std::cout << "\n========== TOP BAN CHAY ==========\n";
                std::cout << std::left
                          << std::setw(6)  << "STT"
                          << std::setw(10) << "Ma SP"
                          << std::setw(25) << "Ten san pham"
                          << "Da ban\n";

                int stt = 1;
                for (const auto& item : dsTop)
                {
                    std::string maSP = item.first;
                    int soLuongBan = item.second;
                    Product* sp = store.TimSanPhamTheoMa(maSP);

                    std::string tenSP = "Da xoa";
                    if (sp != nullptr)
                    {
                        tenSP = sp->GetTenSP();
                    }

                    std::cout << std::left
                              << std::setw(6)  << stt
                              << std::setw(10) << maSP
                              << std::setw(25) << tenSP
                              << soLuongBan << '\n';
                    stt++;
                }
                break;
            }

            case 3:
            {
                std::cout << "Nhap nguong sap het hang: ";
                int nguong = NhapSoNguyen();

                std::vector<Product*> ds = store.SapHetHang(nguong);
                if (ds.empty())
                {
                    std::cout << "Khong co san pham sap het hang!\n";
                    break;
                }
                for (const Product* sp : ds)
                {
                    sp->XuatThongTin(std::cout);
                    std::cout << "\n\n";
                }
                break;
            }

            case 4:
            {
                std::vector<Product*> ds = store.SanPhamHetHang();
                if (ds.empty())
                {
                    std::cout << "Khong co san pham het hang!\n";
                    break;
                }
                for (const Product* sp : ds)
                {
                    sp->XuatThongTin(std::cout);
                    std::cout << "\n\n";
                }
                break;
            }

            case 5:
                store.SapXepTheoGia(true);
                store.InDanhSachSP(std::cout);
                break;

            case 6:
                store.SapXepTheoGia(false);
                store.InDanhSachSP(std::cout);
                break;

            case 0:
                return;

            default:
                std::cout << "Lua chon khong hop le!\n";
                break;
        }
    }
}
