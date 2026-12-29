#include "Manager.h"
#include "OnlineStore.h"
#include "Customer.h"
#include "Order.h"
#include "product.h"
#include "Date.h"
#include <iostream>
#include <limits>

Manager::Manager() : Employee() {}

std::string Manager::GetRole() const { return "Manager"; }

double Manager::DoanhThuTheoNgay(const OnlineStore& store, const Date& ngay) const {
    return store.DoanhThuTheoNgay(ngay);
}

std::vector<std::pair<std::string, int>>
Manager::TopBanChay(const OnlineStore& store, int n) const {
    return store.TopBanChay(n);
}

std::vector<Product*> Manager::SapHetHang(const OnlineStore& store, int nguong) const {
    return store.SapHetHang(nguong);
}

void Manager::SapXepTheoGia(OnlineStore& store, bool tangdan) {
    store.SapXepTheoGia(tangdan);
}

bool Manager::ThemKhachHang(OnlineStore& store, const Customer& kh) {
    return store.ThemKhachHang(kh);
}

bool Manager::XemThongTinKhachHang(const OnlineStore& store, const std::string& ma,
                                   std::ostream& out) const {
    return store.XemThongTinKhachHang(ma, out);
}

Order* Manager::TaoDonHang(OnlineStore& store, const std::string& maKH,
                           const std::vector<std::pair<std::string, int>>& dsMua,
                           const Date& homnay) {
    return store.TaoDonHang(maKH, dsMua, homnay);
}

void Manager::Menu(OnlineStore& store) {
    int chon;
    do {
        std::cout << "\n===== MENU QUAN LY =====\n"
                  << "1. Chuc nang nhan vien\n"
                  << "2. Doanh thu theo ngay\n"
                  << "3. Top ban chay\n"
                  << "4. San pham sap het\n"
                  << "5. Sap xep theo gia\n"
                  << "6. Them khach hang\n"
                  << "7. Xem thong tin khach hang\n"
                  << "8. Tao don hang\n"
                  << "0. Thoat\n"
                  << "Chon: ";
        if (!(std::cin >> chon)) {
            if (std::cin.eof()) return;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            chon = -1;
        }

        switch (chon) {
        case 1:
            Employee::Menu(store);
            break;
        case 2: {
            Date ngay;
            std::cout << "Nhap ngay: ";
            if (std::cin >> ngay)
                std::cout << "Doanh thu: " << DoanhThuTheoNgay(store, ngay) << '\n';
            break;
        }
        case 3: {
            int n;
            std::cout << "Lay top may: ";
            if (std::cin >> n)
                for (const auto& p : TopBanChay(store, n))
                    std::cout << p.first << " : " << p.second << '\n';
            break;
        }
        case 4: {
            int nguong;
            std::cout << "Nguong ton kho: ";
            if (std::cin >> nguong)
                for (Product* sp : SapHetHang(store, nguong))
                    std::cout << *sp << '\n';
            break;
        }
        case 5: {
            int kieu;
            std::cout << "1. Tang dan  2. Giam dan: ";
            if (std::cin >> kieu && (kieu == 1 || kieu == 2)) {
                SapXepTheoGia(store, kieu == 1);
                std::cout << "Da sap xep\n";
            }
            break;
        }
        case 6: {
            Customer kh;
            if (std::cin >> kh)
                std::cout << (ThemKhachHang(store, kh) ? "Da them\n" : "Them that bai\n");
            break;
        }
        case 7: {
            std::string ma;
            std::cout << "Ma khach hang: ";
            std::cin >> ma;
            if (!XemThongTinKhachHang(store, ma, std::cout))
                std::cout << "Khong tim thay\n";
            break;
        }
        case 8: {
            std::string maKH, maSP;
            int soLuong;
            Date homnay;
            std::vector<std::pair<std::string, int>> dsMua;

            std::cout << "Ma khach hang: ";
            std::cin >> maKH;
            std::cout << "Ngay lap don: ";
            std::cin >> homnay;
            while (std::cout << "Ma SP (0 de dung): ", std::cin >> maSP && maSP != "0") {
                std::cout << "So luong: ";
                if (!(std::cin >> soLuong)) break;
                dsMua.push_back({maSP, soLuong});
            }

            if (std::cin) {
                Order* don = TaoDonHang(store, maKH, dsMua, homnay);
                if (don) std::cout << *don << '\n';
                else std::cout << "Tao don that bai\n";
            }
            break;
        }
        case 0:
            break;
        default:
            std::cout << "Lua chon khong hop le\n";
        }

        if (!std::cin && !std::cin.eof()) {   // nhap sai kieu o ben trong
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Du lieu khong hop le\n";
        }
    } while (chon != 0);
}