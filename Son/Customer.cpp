#include "Customer.h"
#include "../Triet/OnlineStore.h"
#include "../Hoang/product.h"
#include "../Hoang/Order.h"
#include "Date.h"
#include <iomanip>
#include "NhapLieu.h"

Customer::Customer() : User() {}

Customer::Customer(const std::string& ma, const std::string& ten, const std::string& sdt, const std::string& diachi)
{
    this->ma = std::move(ma);
    this->ten = std::move(ten);
    if(sdt.size() !=  10)
    {
        throw LoiDuLieu("So dien thoai khong hop le");
    }
    else 
    this->sdt = std::move(sdt);
    this->diachi = std::move(diachi);
}
bool Customer::MenuThongTinChiTiet(Product * sp,int &soluong)
{
    std::cout << "\n======= THONG TIN SAN PHAM =======\n";
        sp->XuatThongTin(std::cout);
        std::cout << '\n';

        std::cout << "Nhap so luong muon mua (0 de quay lai): ";
        soluong = NhapLuaChon();

        if (soluong == 0)
            return 0;
        else if (soluong < 0)
        {
            std::cout << "So luong khong hop le !!\n";
            return 0;
        }
        return 1;
}

void Customer::MenuXacNhanDonHang(OnlineStore& store,const std::vector<std::pair<std::string, int>>& dsMua)
{
    double tongTien = 0;
    int chon;

    if (dsMua.empty())
        return;

    std::cout << "\n========== XAC NHAN DON HANG ==========\n";
    std::cout << "Ma khach hang: " << GetMa() << '\n';
    std::cout << "Ten khach hang: " << GetTen() << '\n';

    std::cout << std::left << std::setw(10) << "Ma SP" << std::setw(25) << "Ten san pham" << std::setw(12) << "Don gia" << std::setw(8) << "SL" << "Thanh tien\n";

    for (const auto& tmp : dsMua)
    {
        Product* sp = store.TimSanPhamTheoMa(tmp.first);
        double thanhTien = sp->GetGiaCuoi() * tmp.second;
        std::cout << std::left
                  << std::setw(10) << tmp.first
                  << std::setw(25) << sp->GetTenSP()
                  << std::setw(12) << sp->GetGiaCuoi()
                  << std::setw(8) << tmp.second
                  << thanhTien << '\n';

        tongTien += thanhTien;
    }

    std::cout << "----------------------------------------\n";
    std::cout << "Tong tien: " << tongTien << " VND\n";
    std::cout << "1. Xac nhan mua hang\n";
    std::cout << "0. Huy giao dich\n";
    std::cout << "Nhap lua chon: ";

    chon = NhapLuaChon();

    if (chon != 1)
    {
        std::cout << "Da huy giao dich!\n";
        return;
    }

    try
{
    Order* od = MuaNgay(store, dsMua, store.GetNgayHienTai());

    if (od != nullptr)
    {
        std::cout << "\n===== MUA HANG THANH CONG =====\n";
        std::cout << "Ma don hang: " << od->GetMa() << '\n';
        std::cout << "Ngay mua: " << od->GetNgay() << '\n';
        std::cout << "Tong tien: " << od->TinhTongTien() << " VND\n";
    }
    else
    {
        std::cout << "Mua hang that bai!\n";
    }
}
catch (const std::exception& e)
{
    std::cerr << e.what() << '\n';
}
}


void Customer::ThemVaoDsMua(Product* sp,std::vector<std::pair<std::string, int>>& dsMua,std::string ma,int soluong)
{
    if (soluong <= 0 || soluong > sp->GetSoLuong())
    {
        std::cout << "So luong mua khong hop le!\n";
        return;
    }

    for (auto& tmp : dsMua)
    {
        if (tmp.first == ma)
        {
            if (soluong > sp->GetSoLuong() - tmp.second)
            {
                std::cout << "Vuot qua so luong ton kho!\n";
                return;
            }

            tmp.second += soluong;

            std::cout << "DA THEM VAO DANH SACH MUA\n";
            return;
        }
    }

    dsMua.push_back({ma, soluong});

    std::cout << "DA THEM VAO DANH SACH MUA\n";
}


void Customer::MenuMuaHang(OnlineStore& store)
{
    std::vector<std::pair<std::string, int>> dsMua;
    std::string ma;
    int soluong;

    while (true)
    {
        std::cout << "\n================ MUA HANG ================\n";
        std::cout << std::left
                  << std::setw(10) << "Ma SP"
                  << std::setw(25) << "Ten san pham"
                  << std::setw(15) << "Gia"
                  << "Ton kho\n";

        for (const auto& sp : store.GetDanhSachSP())
        {
            std::cout << std::left
                      << std::setw(10) << sp->GetMaSP()
                      << std::setw(25) << sp->GetTenSP()
                      << std::setw(15) << sp->GetGiaCuoi();

            if (sp->GetSoLuong() == 0)
                std::cout << "HET HANG\n";
            else
                std::cout << sp->GetSoLuong() << '\n';
        }

    std::cout << "\n Nhap ma san pham de mua (\"-\" de ket thuc): ";
    std::cin >> ma;
    XoaManHinh();
    if (ma == "-")
        break;
    else 
    {
        Product* sp = store.TimSanPhamTheoMa(ma);
        
        if (sp == nullptr)
        {
            std::cout << "Khong tim thay ma san pham\n";
            continue;
        }
        else if(sp->GetSoLuong() == 0)
        {
            std::cout << "San pham da het hang !!\n";
            continue;
        }
        else 
        {
            if(MenuThongTinChiTiet(sp,soluong))
            {
                ThemVaoDsMua(sp,dsMua,ma,soluong);
            }
            else 
            continue;
        }
    }
    }

    MenuXacNhanDonHang(store,dsMua);
}   

void Customer::MenuTimKiem(const OnlineStore& store)
{
    std::string ma;
    int chon;

    while (true)
    {
        std::cout << "\n================TIM KIEM SAN PHAM================\n";
        std::cout << "Nhap ma san pham (0 de quay lai): ";

        if (!(std::cin >> ma))
            return;
        XoaManHinh();

        if (ma == "0")
            return;

        Product* sp = store.TimSanPhamTheoMa(ma);

        if (sp == nullptr)
        {
            std::cout << "Khong tim thay san pham!\n";
            continue;
        }

        std::cout << "\nDa tim thay san pham!\n";
        std::cout << "======= THONG TIN CHI TIET =======\n";

        sp->XuatThongTin(std::cout);

        std::cout << "\n----------------------------------------\n";
        std::cout << "1. Tim kiem san pham khac\n";
        std::cout << "0. Quay lai menu khach hang\n";
        std::cout << "Nhap lua chon: ";

        chon = NhapLuaChon();

        if (chon == 0)
            return;
    }
}

bool Customer::XemLichSuMuaHang(const OnlineStore& store,std::ostream& out) const
{
    return store.XemLichSuMuaHang(ma,out);
}

void Customer::Menu(OnlineStore& store) 
{
    int chon;
    do
    {
        std::cout << "\n===== MENU KHACH HANG =====\n";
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
                if (!XemLichSuMuaHang(store,std::cout))
                    std::cout << "Ban chua co don hang nao!\n";
                break;

            case 0:
                std::cout << "Dang xuat thanh cong!\n";
                std::cin.get();
                return;

            default:
                std::cout << "Lua chon khong hop le!\n";

    } 
}while (chon != 0);
}

std::string Customer::GetRole() const
{
    return "Customer";
}

std::string Customer::GetSDT() const
{
    return sdt;
}

std::string Customer::GetDiaChi() const
{
    return diachi;
}

void Customer::SetSDT(const std::string& sdt)
{
    if (sdt.size() != 10)
        throw LoiDuLieu("So dien thoai khong hop le");
    this->sdt = sdt;
}

void Customer::SetDiaChi(const std::string& diachi)
{
    this->diachi = diachi;
}

Order* Customer::MuaNgay(OnlineStore& store, const std::vector<std::pair<std::string, int>>& dsMua, const Date& homnay)
{
    return store.TaoDonHang(ma, dsMua, homnay);
}

bool Customer::KiemTraSDT() const
{
    if (sdt.size() != 10 || sdt[0] != '0')
        return false;

    for (char c : sdt)
    {
        if (c < '0' || c > '9')
            return false;
    }

    return true;
}