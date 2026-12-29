#include "OnlineStore.h"
#include "../Son/NgoaiLe.h"
OnlineStore::OnlineStore() = default;
Customer* OnlineStore::TimKhachHang (const std::string& ma){
    for (Customer& kh : dskhachhang){
        if(kh.GetMa() == ma){
            return &kh;
        }
    }
    return nullptr;
}
Product* OnlineStore::TimSanPhamTheoMa(const std::string& ma) const{
        for(const std::unique_ptr<Product>& sp : dssanpham){
            if(sp->GetMaSP() == ma){
                return sp.get();
            }
        }
        return nullptr;
}
std::vector<Product*> OnlineStore::TimKiemSanPham(const std::string& loai, const std::string& mau, 
double giatu,double giaden) const{
    std::vector<Product*> kq;
    for (const std::unique_ptr<Product>& sp : dssanpham){s
        if (sp->GetTheLoai() == loai && sp->GetMauSac() == mau && sp->GetGiaCuoi() >= giatu
        && sp->GetGiaCuoi() <= giaden){
            kq.push_back(sp.get());
    }
}
    return kq;
}
Order* OnlineStore::TaoDonHang(const std::string& maKH, const std::veector<std::pair<std::string, int& dsMua,
const Date& homnay){

}
