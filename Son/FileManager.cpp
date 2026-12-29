#include "FileManager.h"
//Luu San Pham vao
bool FileManager::LuuSanPham(const std::vector<std::unique_ptr<Product>>& ds, const std::string& tenfile) const
{
    std::fstream fileout(tenfile,std::ios::out);
    if (!fileout.is_open())
        throw LoiDuLieu("Khong mo duoc file !!");
    else
    {
        fileout << "loai,maSp,tenSp,ThuongHieu,mauSac,chatlieu,gia,soluong,kieudang,gioitinh,sizegiay,loaigiay,loaiphukien\n";
        
    }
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



