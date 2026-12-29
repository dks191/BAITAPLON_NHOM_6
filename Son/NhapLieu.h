#pragma once

#include <iostream>
#include <limits>
#include <cstdlib>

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

// Doc mot so nguyen tu ban phim.
// Nhap sai (chu, ky tu dac biet...) thi bao loi va cho nhap lai, tranh lap vo han.
// Neu het du lieu vao (EOF) thi tra ve 0 de cac menu tu thoat.
inline int NhapSoNguyen(std::istream& in = std::cin)
{
    int x;
    while (!(in >> x))
    {
        if (in.eof())
            return 0;
        in.clear();
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Khong hop le, vui long nhap so nguyen: ";
    }
    return x;
}

// Doc lua chon cua menu, sau do xoa man hinh de chi hien phan tiep theo.
inline int NhapLuaChon(std::istream& in = std::cin)
{
    int x = NhapSoNguyen(in);
    XoaManHinh();
    return x;
}

// Doc mot so thuc tu ban phim (dung cho gia tien).
inline double NhapSoThuc(std::istream& in = std::cin)
{
    double x;
    while (!(in >> x))
    {
        if (in.eof())
            return 0;
        in.clear();
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Khong hop le, vui long nhap so: ";
    }
    return x;
}
