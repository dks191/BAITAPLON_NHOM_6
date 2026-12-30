#include "FileManager.h"
#include "NgoaiLe.h"
#include "accessory.h"
#include "clothes.h"
#include "shoes.h"
#include <fstream>
#include <iomanip>
#include <map>
#include <sstream>

// Ham phu: xoa ky tu '\r' o cuoi dong neu file luu kieu Windows (CRLF)
static void XoaKyTuXuongDongWindows(std::string& dong)
{
    if (!dong.empty() && dong.back() == '\r')
    {
        dong.pop_back();
    }
}

bool FileManager::LuuSanPham(const std::vector<std::unique_ptr<Product>>& ds, const std::string& tenfile) const
{
    std::ofstream out(tenfile);
    if (!out.is_open())
    {
        throw LoiFile("Khong mo duoc file: " + tenfile);
    }

    out << std::fixed << std::setprecision(0);
    out << "loai,maSP,tenSP,ThuongHieu,mauSac,chatlieu,gia,soLuong,kieudang,gioitinh,sizegiay,loaigiay,loaiphukien\n";

    for (const auto& sp : ds)
    {
        const Clothes* cl = dynamic_cast<const Clothes*>(sp.get());
        const Shoes* sh = dynamic_cast<const Shoes*>(sp.get());
        const Accessory* acc = dynamic_cast<const Accessory*>(sp.get());

        // Xac dinh ten loai de ghi vao cot dau tien
        std::string tenLoai;
        if (cl != nullptr)
        {
            tenLoai = "Clothes";
        }
        else if (sh != nullptr)
        {
            tenLoai = "Shoes";
        }
        else
        {
            tenLoai = "Accessory";
        }

        // Ghi cac thuoc tinh chung
        out << tenLoai << ","
            << sp->GetMaSP() << ","
            << sp->GetTenSP() << ","
            << sp->GetThuongHieu() << ","
            << sp->GetMauSac() << ","
            << sp->GetChatLieu() << ","
            << sp->GetGia() << ","
            << sp->GetSoLuong() << ",";

        // Ghi cac thuoc tinh rieng theo tung loai
        if (cl != nullptr)
        {
            out << cl->GetKieuDang() << "," << cl->GetGioiTinh() << ",-,-,-\n";
        }
        else if (sh != nullptr)
        {
            out << "-,-," << sh->GetSizeGiay() << "," << sh->GetLoaiGiay() << ",-\n";
        }
        else if (acc != nullptr)
        {
            out << "-,-,-,-," << acc->GetLoaiPhuKien() << "\n";
        }
        else
        {
            out << "-,-,-,-,-\n";
        }
    }

    if (!out)
    {
        return false;
    }
    return true;
}

std::vector<std::unique_ptr<Product>> FileManager::DocSanPham(const std::string& tenfile) const
{
    std::ifstream in(tenfile);
    if (!in.is_open())
    {
        throw LoiFile("Khong mo duoc file: " + tenfile);
    }

    std::vector<std::unique_ptr<Product>> dsSanPham;
    std::string dong;

    // Bo qua dong tieu de dau tien
    std::getline(in, dong);

    while (std::getline(in, dong))
    {
        XoaKyTuXuongDongWindows(dong);
        if (dong.empty())
        {
            continue;
        }

        // Tach cac cot theo dau phay
        std::vector<std::string> cot;
        std::stringstream ss(dong);
        std::string truong;
        while (std::getline(ss, truong, ','))
        {
            cot.push_back(truong);
        }

        if (cot.size() != 13)
        {
            throw LoiDuLieu("Sai so luong cot trong file: " + tenfile);
        }

        double gia = std::stod(cot[6]);
        int soLuong = std::stoi(cot[7]);

        if (cot[0] == "Clothes")
        {
            dsSanPham.push_back(std::make_unique<Clothes>(
                cot[1], cot[2], cot[3], cot[4], cot[5], gia, soLuong, cot[8], cot[9]
            ));
        }
        else if (cot[0] == "Shoes")
        {
            int sizeGiay = std::stoi(cot[10]);
            dsSanPham.push_back(std::make_unique<Shoes>(
                cot[1], cot[2], cot[3], cot[4], cot[5], gia, soLuong, sizeGiay, cot[11]
            ));
        }
        else if (cot[0] == "Accessory")
        {
            dsSanPham.push_back(std::make_unique<Accessory>(
                cot[1], cot[2], cot[3], cot[4], cot[5], gia, soLuong, cot[12]
            ));
        }
        else
        {
            throw LoiDuLieu("Loai san pham khong hop le: " + cot[0]);
        }
    }

    return dsSanPham;
}

bool FileManager::LuuKhachHang(const std::vector<Customer>& ds, const std::string& tenfile) const
{
    std::ofstream out(tenfile);
    if (!out.is_open())
    {
        throw LoiFile("Khong mo duoc file: " + tenfile);
    }

    out << "ma,ten,sdt,diachi\n";
    for (const Customer& kh : ds)
    {
        out << kh.GetMa() << ","
            << kh.GetTen() << ","
            << kh.GetSDT() << ","
            << kh.GetDiaChi() << "\n";
    }

    if (!out)
    {
        return false;
    }
    return true;
}

std::vector<Customer> FileManager::DocKhachHang(const std::string& tenfile) const
{
    std::ifstream in(tenfile);
    if (!in.is_open())
    {
        throw LoiFile("Khong mo duoc file: " + tenfile);
    }

    std::vector<Customer> dsKhachHang;
    std::string dong;
    std::getline(in, dong);

    while (std::getline(in, dong))
    {
        XoaKyTuXuongDongWindows(dong);
        if (dong.empty())
        {
            continue;
        }

        std::string ma, ten, sdt, diachi;
        std::stringstream ss(dong);
        std::getline(ss, ma, ',');
        std::getline(ss, ten, ',');
        std::getline(ss, sdt, ',');
        std::getline(ss, diachi);

        Customer kh(ma, ten, sdt, diachi);
        dsKhachHang.push_back(kh);
    }

    return dsKhachHang;
}

bool FileManager::LuuDonHang(const std::vector<Order>& ds, const std::string& tepDonHang, const std::string& tepChiTiet) const
{
    std::ofstream outDH(tepDonHang);
    std::ofstream outCT(tepChiTiet);
    if (!outDH.is_open() || !outCT.is_open())
    {
        throw LoiFile("Khong mo duoc file don hang!");
    }

    outCT << std::fixed << std::setprecision(0);
    outDH << "ma,maKH,ngay\n";
    outCT << "maDH,maSP,tenSP,soLuong,donGiaMua\n";

    for (const Order& dh : ds)
    {
        outDH << dh.GetMa() << ","
              << dh.GetMaKH() << ","
              << dh.GetNgay() << "\n";

        for (const OrderItem& ct : dh.GetDanhSachChiTiet())
        {
            outCT << dh.GetMa() << ","
                  << ct.GetMaSP() << ","
                  << ct.GetTenSP() << ","
                  << ct.GetSoLuong() << ","
                  << ct.GetDonGiaMua() << "\n";
        }
    }

    if (!outDH || !outCT)
    {
        return false;
    }
    return true;
}

std::vector<Order> FileManager::DocDonHang(const std::string& tepDonHang, const std::string& tepChiTiet) const
{
    std::ifstream inDH(tepDonHang);
    std::ifstream inCT(tepChiTiet);
    if (!inDH.is_open() || !inCT.is_open())
    {
        throw LoiFile("Khong mo duoc file don hang!");
    }

    // Buoc 1: Doc chi tiet don hang va gom theo ma don hang
    std::map<std::string, std::vector<OrderItem>> dsChiTietTheoMa;
    std::string dong;
    std::getline(inCT, dong);

    while (std::getline(inCT, dong))
    {
        XoaKyTuXuongDongWindows(dong);
        if (dong.empty())
        {
            continue;
        }

        std::string maDH, maSP, tenSP, strSL, strGia;
        std::stringstream ss(dong);
        std::getline(ss, maDH, ',');
        std::getline(ss, maSP, ',');
        std::getline(ss, tenSP, ',');
        std::getline(ss, strSL, ',');
        std::getline(ss, strGia);

        int soLuong = std::stoi(strSL);
        double donGia = std::stod(strGia);
        OrderItem item(maSP, tenSP, soLuong, donGia);
        dsChiTietTheoMa[maDH].push_back(item);
    }

    // Buoc 2: Doc danh sach don hang va ghep voi chi tiet tuong ung
    std::vector<Order> dsDonHang;
    std::getline(inDH, dong);

    while (std::getline(inDH, dong))
    {
        XoaKyTuXuongDongWindows(dong);
        if (dong.empty())
        {
            continue;
        }

        std::string maDH, maKH, strNgay;
        std::stringstream ss(dong);
        std::getline(ss, maDH, ',');
        std::getline(ss, maKH, ',');
        std::getline(ss, strNgay);

        if (dsChiTietTheoMa.find(maDH) == dsChiTietTheoMa.end())
        {
            throw LoiDuLieu("Don hang khong co chi tiet: " + maDH);
        }

        Date ngayDat(strNgay);
        Order dh(maDH, maKH, dsChiTietTheoMa[maDH], ngayDat);
        dsDonHang.push_back(dh);
    }

    return dsDonHang;
}
