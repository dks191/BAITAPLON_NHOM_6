#include "Customer.h"
#include "Invoice.h"
#include "NgoaiLe.h"
#include "NhapLieu.h"
#include "OnlineStore.h"
#include "Order.h"
#include "product.h"
#include <iomanip>

Customer::Customer() : User() {}

bool Customer::KiemTraSDT(const std::string& soDT)
{
    if (soDT.size() != 10)
    {
        return false;
    }
    if (soDT[0] != '0')
    {
        return false;
    }
    for (char c : soDT)
    {
        if (c < '0' || c > '9')
        {
            return false;
        }
    }
    return true;
}

bool Customer::KiemTraSDT() const
{
    return Customer::KiemTraSDT(sdt);
}

Customer::Customer(const std::string& ma, const std::string& ten, const std::string& sdt, const std::string& diachi)
    : User(ma, ten)
{
    if (ma.empty() || ten.empty() || diachi.empty())
    {
        throw LoiDuLieu("Thong tin khach hang khong duoc de trong!");
    }
    if (!Customer::KiemTraSDT(sdt))
    {
        throw LoiDuLieu("So dien thoai phai gom 10 chu so va bat dau bang 0!");
    }
    this->sdt = sdt;
    this->diachi = diachi;
}

std::string Customer::GetSDT() const
{
    return sdt;
}

std::string Customer::GetDiaChi() const
{
    return diachi;
}

void Customer::SetSDT(const std::string& sdtMoi)
{
    if (!Customer::KiemTraSDT(sdtMoi))
    {
        throw LoiDuLieu("So dien thoai khong hop le!");
    }
    sdt = sdtMoi;
}

void Customer::SetDiaChi(const std::string& diaChiMoi)
{
    if (diaChiMoi.empty())
    {
        throw LoiDuLieu("Dia chi khong duoc rong!");
    }
    diachi = diaChiMoi;
}

std::string Customer::GetRole() const
{
    return "Customer";
}

Order* Customer::MuaNgay(OnlineStore& store, const std::vector<std::pair<std::string, int>>& dsMua, const Date& homnay)
{
    return store.TaoDonHang(ma, dsMua, homnay);
}

// Dem tong so luong cua mot ma san pham da co trong gio hang tam
static int DemSoLuongTrongGio(const std::vector<std::pair<std::string, int>>& dsMua, const std::string& maSP)
{
    int tong = 0;
    for (const auto& item : dsMua)
    {
        if (item.first == maSP)
        {
            tong += item.second;
        }
    }
    return tong;
}

void Customer::MenuMuaHang(OnlineStore& store)
{
    std::vector<std::pair<std::string, int>> dsMua;

    // Buoc 1: Chon tung san pham dua vao gio hang
    while (true)
    {
        std::cout << "\n========================= MUA HANG =========================\n";
        std::cout << std::left
                  << std::setw(8)  << "Ma SP"
                  << std::setw(24) << "Ten san pham"
                  << std::setw(12) << "Gia"
                  << std::setw(10) << "Ton kho"
                  << std::setw(12) << "Trong gio"
                  << "Con lai\n";
        std::cout << "--------------------------------------------------------------------\n";

        for (const auto& sp : store.GetDanhSachSP())
        {
            int tonKho = sp->GetSoLuong();
            int trongGio = DemSoLuongTrongGio(dsMua, sp->GetMaSP());
            int conLai = tonKho - trongGio;

            std::cout << std::left
                      << std::setw(8)  << sp->GetMaSP()
                      << std::setw(24) << sp->GetTenSP()
                      << std::setw(12) << sp->GetGiaCuoi();

            if (tonKho == 0)
            {
                std::cout << std::setw(10) << "HET HANG";
            }
            else
            {
                std::cout << std::setw(10) << tonKho;
            }

            std::cout << std::setw(12) << trongGio;

            if (conLai < 0)
            {
                std::cout << "VUOT KHO\n";
            }
            else
            {
                std::cout << conLai << '\n';
            }
        }

        std::string maSP = NhapChuoi("\nNhap ma SP muon mua (\"-\" de xac nhan don): ");
        XoaManHinh();

        if (maSP == "-")
        {
            break;
        }

        Product* sp = store.TimSanPhamTheoMa(maSP);
        if (sp == nullptr)
        {
            std::cout << "Khong tim thay ma san pham!\n";
            continue;
        }
        if (sp->GetSoLuong() == 0)
        {
            std::cout << "San pham da het hang!\n";
            continue;
        }

        int daChon = DemSoLuongTrongGio(dsMua, maSP);
        int conLai = sp->GetSoLuong() - daChon;

        std::cout << "\n======= THONG TIN SAN PHAM =======\n";
        sp->XuatThongTin(std::cout);
        std::cout << "\nTrong gio  : " << daChon;
        std::cout << "\nCon lai    : " << conLai;
        std::cout << "\n\nNhap so luong muon mua (0 de huy): ";

        int soLuong = NhapLuaChon();
        if (soLuong <= 0)
        {
            continue;
        }

        dsMua.push_back(std::make_pair(maSP, soLuong));
        std::cout << "Da them " << sp->GetTenSP() << " x" << soLuong << " vao gio hang.\n";
    }

    if (dsMua.empty())
    {
        return;
    }

    // Buoc 2: Hien thi gio hang de khach xac nhan
    double tongTien = 0;
    std::cout << "\n========== XAC NHAN DON HANG ==========\n";
    std::cout << "Khach hang: " << ten << " (" << ma << ")\n";
    std::cout << std::left
              << std::setw(10) << "Ma SP"
              << std::setw(25) << "Ten san pham"
              << std::setw(12) << "Don gia"
              << std::setw(8)  << "SL"
              << "Thanh tien\n";

    for (const auto& item : dsMua)
    {
        std::string maSP = item.first;
        int soLuong = item.second;
        Product* sp = store.TimSanPhamTheoMa(maSP);
        if (sp == nullptr)
        {
            continue;
        }

        double thanhTien = sp->GetGiaCuoi() * soLuong;
        tongTien += thanhTien;

        std::cout << std::left
                  << std::setw(10) << maSP
                  << std::setw(25) << sp->GetTenSP()
                  << std::setw(12) << sp->GetGiaCuoi()
                  << std::setw(8)  << soLuong
                  << thanhTien << '\n';
    }

    std::cout << "----------------------------------------\n";
    std::cout << "Tong tien: " << tongTien << " VND\n";
    std::cout << "1. Xac nhan mua hang\n";
    std::cout << "0. Huy giao dich\n";
    std::cout << "Nhap lua chon: ";

    int xacNhan = NhapLuaChon();
    if (xacNhan != 1)
    {
        std::cout << "Da huy giao dich!\n";
        return;
    }

    // Buoc 3: Tao don hang va in hoa don (bat ngoai le neu vuot ton kho)
    try
    {
        Order* od = MuaNgay(store, dsMua, store.GetNgayHienTai());
        std::cout << "\n===== MUA HANG THANH CONG =====\n\n";

        std::string maHoaDon = "HD-" + od->GetMa();
        Invoice hoaDon(maHoaDon, od, 0.1);
        hoaDon.InHoaDon(std::cout);
    }
    catch (const LoiTonKho& e)
    {
        std::cout << "[LOI TON KHO] " << e.what() << '\n';
        std::cout << "Don hang bi huy, so luong ton kho khong thay doi.\n";
    }
    catch (const std::exception& e)
    {
        std::cout << "[LOI] " << e.what() << '\n';
    }
}

void Customer::MenuTimKiem(const OnlineStore& store) const
{
    while (true)
    {
        std::cout << "\n========== TIM KIEM SAN PHAM ==========\n";
        std::string maSP = NhapChuoi("Nhap ma san pham (0 de quay lai): ");
        XoaManHinh();

        if (maSP == "0")
        {
            return;
        }

        Product* sp = store.TimSanPhamTheoMa(maSP);
        if (sp == nullptr)
        {
            std::cout << "Khong tim thay san pham!\n";
            continue;
        }

        std::cout << "\n======= THONG TIN CHI TIET =======\n";
        sp->XuatThongTin(std::cout);
        std::cout << '\n';
    }
}

void Customer::Menu(OnlineStore& store)
{
    int chon = -1;
    while (chon != 0)
    {
        std::cout << "\n===== MENU KHACH HANG (" << ma << " - " << ten << ") =====\n";
        std::cout << "1. Mua hang\n";
        std::cout << "2. Tim kiem san pham\n";
        std::cout << "3. Xem lich su mua hang\n";
        std::cout << "0. Dang xuat\n";
        std::cout << "Nhap lua chon: ";
        chon = NhapLuaChon();

        switch (chon)
        {
            case 1:
                MenuMuaHang(store);
                break;

            case 2:
                MenuTimKiem(store);
                break;

            case 3:
                std::cout << "\n===== LICH SU MUA HANG =====\n";
                if (!store.XemLichSuMuaHang(ma, std::cout))
                {
                    std::cout << "Ban chua co don hang nao!\n";
                }
                break;

            case 0:
                std::cout << "Dang xuat thanh cong!\n";
                return;

            default:
                std::cout << "Lua chon khong hop le!\n";
                break;
        }
    }
}
