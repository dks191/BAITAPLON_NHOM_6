#include "Order.h"
#include "NgoaiLe.h"
#include <numeric>

Order::Order(const std::string& ma, const std::string& maKH, const std::vector<OrderItem>& dsChiTiet, const Date& ngay)
{
    if (dsChiTiet.empty())
    {
        throw LoiDuLieu("Don hang phai co it nhat mot san pham!");
    }

    this->ma = ma;
    this->maKH = maKH;
    this->dsChiTiet = dsChiTiet;
    this->ngay = ngay;
}

std::string Order::GetMa() const
{
    return ma;
}

std::string Order::GetMaKH() const
{
    return maKH;
}

const std::vector<OrderItem>& Order::GetDanhSachChiTiet() const
{
    return dsChiTiet;
}

Date Order::GetNgay() const
{
    return ngay;
}

double Order::TinhTongTien() const
{
    // Dung std::accumulate (<numeric>) de tinh tong thanh tien cac chi tiet
    double tong = std::accumulate(
        dsChiTiet.begin(),
        dsChiTiet.end(),
        0.0,
        [](double tongHienTai, const OrderItem& ct)
        {
            return tongHienTai + ct.TinhThanhTien();
        }
    );
    return tong;
}

std::ostream& operator<<(std::ostream& out, const Order& od)
{
    out << "Ma don: " << od.ma
        << " | Ma KH: " << od.maKH
        << " | Ngay: " << od.ngay << '\n';

    for (const OrderItem& ct : od.dsChiTiet)
    {
        out << "   - " << ct << '\n';
    }

    out << "   => Tong tien: " << od.TinhTongTien() << " VND";
    return out;
}
