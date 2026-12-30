#include "Date.h"
#include "NgoaiLe.h"
#include <limits>
#include <sstream>

Date::Date()
{
    ngay = 1;
    thang = 1;
    nam = 2000;
}

bool Date::hople(int d, int m, int y)
{
    if (y <= 0)
    {
        return false;
    }
    if (m < 1 || m > 12)
    {
        return false;
    }
    if (d < 1)
    {
        return false;
    }

    int soNgayTrongThang = 31;
    if (m == 4 || m == 6 || m == 9 || m == 11)
    {
        soNgayTrongThang = 30;
    }
    else if (m == 2)
    {
        bool laNamNhuan = (y % 400 == 0) || (y % 100 != 0 && y % 4 == 0);
        if (laNamNhuan)
        {
            soNgayTrongThang = 29;
        }
        else
        {
            soNgayTrongThang = 28;
        }
    }

    if (d > soNgayTrongThang)
    {
        return false;
    }
    return true;
}

bool Date::hople() const
{
    return Date::hople(ngay, thang, nam);
}

Date::Date(int d, int m, int y)
{
    ngay = 1;
    thang = 1;
    nam = 2000;
    setnew(d, m, y);
}

Date::Date(const std::string& chuoiNgay)
{
    ngay = 1;
    thang = 1;
    nam = 2000;

    // Kiem tra chuoi chi gom chu so va dung 2 dau '/'
    int soDauGach = 0;
    for (char c : chuoiNgay)
    {
        if (c == '/')
        {
            soDauGach++;
        }
        else if (c < '0' || c > '9')
        {
            throw LoiDuLieu("Sai dinh dang ngay (dd/mm/yyyy)!");
        }
    }
    if (soDauGach != 2 || chuoiNgay.empty() ||
        chuoiNgay.front() == '/' || chuoiNgay.back() == '/')
    {
        throw LoiDuLieu("Sai dinh dang ngay (dd/mm/yyyy)!");
    }

    std::stringstream ss(chuoiNgay);
    std::string sNgay, sThang, sNam;
    std::getline(ss, sNgay, '/');
    std::getline(ss, sThang, '/');
    std::getline(ss, sNam);

    if (sNgay.empty() || sThang.empty() || sNam.empty())
    {
        throw LoiDuLieu("Sai dinh dang ngay (dd/mm/yyyy)!");
    }

    int d = std::stoi(sNgay);
    int m = std::stoi(sThang);
    int y = std::stoi(sNam);
    setnew(d, m, y);
}

void Date::setnew(int d, int m, int y)
{
    if (!Date::hople(d, m, y))
    {
        throw LoiDuLieu("Ngay, thang, nam khong hop le!");
    }
    ngay = d;
    thang = m;
    nam = y;
}

bool Date::operator==(const Date& other) const
{
    return (ngay == other.ngay) && (thang == other.thang) && (nam == other.nam);
}

bool Date::operator<(const Date& other) const
{
    if (nam != other.nam)
    {
        return nam < other.nam;
    }
    if (thang != other.thang)
    {
        return thang < other.thang;
    }
    return ngay < other.ngay;
}

bool Date::operator<=(const Date& other) const
{
    return (*this < other) || (*this == other);
}

std::ostream& operator<<(std::ostream& out, const Date& date)
{
    std::string ketQua;

    if (date.ngay < 10)
    {
        ketQua += "0";
    }
    ketQua += std::to_string(date.ngay);
    ketQua += "/";

    if (date.thang < 10)
    {
        ketQua += "0";
    }
    ketQua += std::to_string(date.thang);
    ketQua += "/";
    ketQua += std::to_string(date.nam);

    out << ketQua;
    return out;
}

std::istream& operator>>(std::istream& in, Date& date)
{
    std::string chuoi;
    while (true)
    {
        in >> std::ws;
        if (!std::getline(in, chuoi))
        {
            return in;
        }
        try
        {
            date = Date(chuoi);
            return in;
        }
        catch (const std::exception& e)
        {
            std::cout << e.what() << " Vui long nhap lai (dd/mm/yyyy): ";
        }
    }
}
