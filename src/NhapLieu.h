#pragma once

#include <cstdlib>
#include <iostream>
#include <limits>
#include <string>
#include "Date.h"

// Xoa man hinh console
inline void XoaManHinh()
{
    std::cout.flush();
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

// Xoa phan ky tu con thua trong bo dem nhap (den het dong)
inline void XoaBoDem(std::istream& in = std::cin)
{
    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Nhap mot so nguyen an toan (nhap sai thi bat nhap lai)
inline int NhapSoNguyen(std::istream& in = std::cin)
{
    int giaTri = 0;
    while (true)
    {
        if (in >> giaTri)
        {
            XoaBoDem(in);
            return giaTri;
        }
        if (in.eof())
        {
            return 0;
        }
        in.clear();
        XoaBoDem(in);
        std::cout << "Khong hop le, vui long nhap so nguyen: ";
    }
}

// Nhap lua chon menu roi xoa man hinh
inline int NhapLuaChon(std::istream& in = std::cin)
{
    int chon = NhapSoNguyen(in);
    XoaManHinh();
    return chon;
}

// Nhap mot so thuc an toan (dung cho gia tien)
inline double NhapSoThuc(std::istream& in = std::cin)
{
    double giaTri = 0;
    while (true)
    {
        if (in >> giaTri)
        {
            XoaBoDem(in);
            return giaTri;
        }
        if (in.eof())
        {
            return 0;
        }
        in.clear();
        XoaBoDem(in);
        std::cout << "Khong hop le, vui long nhap so: ";
    }
}

// Nhap mot dong chu (co the chua dau cach)
inline std::string NhapChuoi(const std::string& thongBao)
{
    std::string ketQua;
    std::cout << thongBao;
    std::cin >> std::ws;
    std::getline(std::cin, ketQua);
    return ketQua;
}

// Nhap ngay theo dinh dang dd/mm/yyyy (nhap sai thi bat nhap lai)
inline Date NhapNgay(const std::string& thongBao)
{
    while (true)
    {
        std::string chuoi = NhapChuoi(thongBao);
        if (std::cin.eof())
        {
            return Date();
        }
        try
        {
            return Date(chuoi);
        }
        catch (const std::exception& e)
        {
            std::cout << e.what() << " Vui long nhap lai.\n";
        }
    }
}

// Kiem tra chuoi co luu vao file CSV duoc khong (khong rong, khong chua dau ',')
inline bool HopLeCSV(const std::string& s)
{
    if (s.empty())
    {
        return false;
    }
    if (s.find(',') != std::string::npos)
    {
        return false;
    }
    return true;
}
