#include "OnlineStore.h"
#include <iostream>
#include <algorithm>
#include <map>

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
    std::ostream& out
) const
{
    for (const Customer& kh : dskhachhang)
    {
        if (kh.GetMa() == ma)
        {
            out << kh << std::endl;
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