#include "FileManager.h"
#include <iomanip>
//Luu San Pham vao
bool FileManager::LuuSanPham(const std::vector<std::unique_ptr<Product>>& ds, const std::string& tenfile) const
{
    std::fstream fileout(tenfile,std::ios::out);
    if (!fileout.is_open())
        throw LoiFile("Khong mo duoc file !!");
    else
    {
        fileout << std::fixed << std::setprecision(0);
        fileout << "loai,maSP,tenSP,ThuongHieu,mauSac,chatlieu,gia,soLuong,kieudang,gioitinh,sizegiay,loaigiay,loaiphukien\n";
        for( auto &sp : ds)
        {
            const Clothes* cl = dynamic_cast<const Clothes*>(sp.get());
            const Shoes* sh = dynamic_cast<const Shoes*>(sp.get());
            const Accessory* acc = dynamic_cast<const Accessory*>(sp.get());
            // thuoc tinh chung (ten loai phai khop voi DocSanPham)
            fileout << (cl != nullptr ? "Clothes" : (sh != nullptr ? "Shoes" : "Accessory")) << "," 
                    << sp->GetMaSP() << ","
                    << sp->GetTenSP() << ","
                    << sp->GetThuongHieu() << ","
                    << sp->GetMauSac() << ","
                    << sp->GetChatLieu() << ","
                    << sp->GetGia() << ","
                    << sp->GetSoLuong() << ",";
                
            // thuoc tinh rieng
            if (cl != nullptr)
            {
                fileout << cl->GetKieuDang() << ","
                        << cl->GetGioiTinh() <<","
                        << "-,-,-";
            }

            else if( sh != nullptr)
            {
                fileout << "-,-,"
                        << sh->GetSizeGiay() << ","
                        << sh->GetLoaiGiay() << ",-";
            }

            else 
            {
                fileout << "-,-,-,-,"
                        << (acc != nullptr ? acc->GetLoaiPhuKien() : std::string("-"));
            }
            fileout << "\n";
        }
    }
    return 1;
}
//Doc file san pham
std::vector<std::unique_ptr<Product>> FileManager::DocSanPham(const std::string &tenfile) const
{
    std::vector<std::unique_ptr<Product>> dssp;
    std::fstream filein(tenfile,std::ios::in);
    if(filein.is_open())
    {
        std::string dong, truong;
        std::getline(filein,dong);
        while(std::getline(filein,dong))
        {
            if (dong.empty() || dong == "\r")
                continue;
            std::vector<std::string> data;
            std::stringstream ss(dong);
            while (std::getline(ss,truong,','))
            {
                data.push_back(truong);
            }

            if (data.size() != 13)
            {
                throw LoiDuLieu("Sai so luong truong du lieu !!");
            }

            double gia = std::stod(data[6]);
            int soluong = std::stoi(data[7]);
            if (gia < 0 || soluong < 0)
            {
                throw LoiDuLieu("Gia hoac so luong khong hop le !!");
            }

            if (data[0] == "Clothes")
            {
                dssp.push_back(std::make_unique<Clothes>(
                    data[1],data[2],data[3],data[4],data[5],gia,soluong,data[8],data[9])
                );
            }

            else if(data[0] == "Shoes")
            {
                int sizegiay = std::stoi(data[10]);
                if (sizegiay < 0)
                    throw LoiDuLieu("Size giay khong hop le !!");
                dssp.push_back(std::make_unique<Shoes>(
                    data[1],data[2],data[3],data[4],data[5],gia,soluong,sizegiay,data[11])
                );
            }
            else if(data[0] == "Accessory")
            {
                dssp.push_back(std::make_unique<Accessory>(
                    data[1],data[2],data[3],data[4],data[5],gia,soluong,data[12])
                );
            }
            else 
                throw LoiDuLieu("Loai san pham khong hop le !!");
        }
    }
    else 
        throw LoiFile("Khong mo duoc file !!");
    return dssp;
}

// quan ly nhap hang

bool FileManager::LuuNhapHang(const std::vector<NhapHang>& ds, const std::string& tenfile) const
{

    std::fstream fileout(tenfile,std::ios::out);
    if (!fileout.is_open())
        throw LoiFile("Khong mo duoc file !!");
    else 
    {
        fileout << "ngay,maSP,soLuongNhap\n";
        for (const auto &nh : ds)
        {
            fileout << nh.GetNgay() << "," << nh.GetMaSP() << "," << nh.GetSoLuongNhap();
            fileout << "\n";
        }
    }
    return 1;
}

std::vector<NhapHang> FileManager::DocNhapHang(const std::string& tenfile) const
{
    std::vector<NhapHang> dsnh;
    std::string dong;

    std::fstream filein(tenfile,std::ios::in);

    if(!filein.is_open())
    {
        throw LoiFile("Khong mo duoc file !!");
    }
    else 
    {
        std::getline(filein,dong);
        while (std::getline(filein,dong))
        {
            std::stringstream ss(dong);
            if (dong.empty() || dong == "\r")
                continue;
            std::string ngay,ma,sl;
            std::getline (ss,ngay,',');
            std::getline(ss,ma,',');
            std::getline(ss,sl);
            

            try 
            {
                Date n(ngay);
                int soluong = std::stoi(sl);
                if (soluong < 0 )
                    throw LoiDuLieu("So luong khong hop le !!");
                NhapHang nh{n,ma,soluong,nullptr};
                dsnh.push_back(nh);
            }
            catch(const std::exception& e)
            {
                std::cerr << e.what();
                throw;
            }

        }
    }
    return dsnh;
}

//quan ly don hang

std::vector<Order> FileManager::DocDonHang(const std::string& tepDonHang, const std::string& tepChiTiet) const
{
    std::fstream filedh(tepDonHang,std::ios::in);
    std::fstream filect(tepChiTiet,std::ios::in);
    std::vector<Order> dsdh;
    std::map<std::string,std::vector<OrderItem>> dsct;

    if (filedh.is_open() && filect.is_open())
    {

        std::string madh, maKH,ngay,linedh,linect;
        std::getline(filedh,linedh);
        std::getline(filect,linect);

        while(std::getline(filect,linect))
        {
            if (linect.empty() || linect == "\r")
                continue;
            std::stringstream ssct(linect);
            std::string madh, masp, tensp, sl ,gia;
            std::getline(ssct,madh,',');
            std::getline(ssct,masp,',');
            std::getline(ssct,tensp,',');
            std::getline(ssct,sl,',');
            std::getline(ssct,gia);
            
            try
            {
                int soluong = std::stoi(sl);
                double price = std::stod(gia);

                OrderItem item{masp,tensp,soluong,price};

                dsct[madh].push_back(item);
            }
            catch(const std::exception& e)
            {
                std::cerr << e.what() << '\n';
                throw;
            }
            
        }

        while(std::getline(filedh,linedh))
        {
            if (linedh.empty() || linedh == "\r")
                continue;
            std::stringstream ssdh(linedh);
            std::getline(ssdh,madh,',');
            std::getline(ssdh,maKH,',');
            std::getline(ssdh,ngay);

            if (dsct.find(madh) == dsct.end())
                throw LoiDuLieu("Don hang khong co chi tiet");

            try
            {
                Date n(ngay);
                Order od{madh,maKH,dsct.at(madh),n};
                dsdh.push_back(od);
            }
            catch(const std::exception& e)
            {
                std::cerr << e.what() << '\n';
                throw;
            }
        }
    }

    else
        throw LoiFile("Khong mo duoc file !!");
    
    return dsdh;
}

bool FileManager::LuuDonHang(const std::vector<Order>& ds, const std::string& tepDonHang, const std::string& tepChiTiet) const
{
    std::fstream filedh(tepDonHang,std::ios::out);
    std::fstream filect(tepChiTiet,std::ios::out);

    if(filedh.is_open() && filect.is_open())
    {
        filect << std::fixed << std::setprecision(0);
        filedh << "ma,maKH,ngay\n";
        filect << "maDH,maSP,tenSP,soLuong,donGiaMua\n";

        for (const auto & order : ds)
        {
            filedh << order.GetMa() << "," << order.GetMaKH() << "," << order.GetNgay();
            filedh << "\n";
            for (const auto & ct : order.GetDanhSachChiTiet())
            {
                filect << order.GetMa() << "," << ct.GetMaSP() << "," << ct.GetTenSP() << "," << ct.GetSoLuong() << "," << ct.GetDonGiaMua();
                filect << "\n";
            }
        }
    }
    else
        throw LoiFile("Khong mo duoc file !!");
    
    return 1;
}

//quan ly khach hang
std::vector<Customer> FileManager::DocKhachHang(const std::string& tenfile) const
{
    std::vector<Customer> dskh;
    std::fstream filekh(tenfile,std::ios::in);
    std::string dong;

    if(filekh.is_open())
    {
        std::getline(filekh,dong);
        while(std::getline(filekh,dong))
        {
            if (dong.empty() || dong == "\r")
                continue;
            std::string ma,ten,sdt,diachi;
            std::stringstream ss(dong);
            std::getline(ss,ma,',');
            std::getline(ss,ten,',');
            std::getline(ss,sdt,',');
            std::getline(ss,diachi);

            try
            {
                Customer kh{ma,ten,sdt,diachi};
                dskh.push_back(kh);
            }
            catch(const std::exception& e)
            {
                std::cerr << e.what() << '\n';
                throw;
            }
            
        }
    }
    else 
        throw LoiFile("Khong mo duoc file !!");

    return dskh;
}

bool FileManager::LuuKhachHang(const std::vector<Customer>& ds, const std::string& tenfile) const
{
    std::fstream filekh(tenfile,std::ios::out);
    if(filekh.is_open())
    {
        filekh << "ma,ten,sdt,diachi\n";
        for (const auto & kh : ds)
        {
            filekh << kh.GetMa() << "," << kh.GetTen() << "," << kh.GetSDT() << "," << kh.GetDiaChi();
            filekh << "\n";
        }
    }
    else 
        throw LoiFile("Khong mo duoc file !!");
    
    return 1;
}