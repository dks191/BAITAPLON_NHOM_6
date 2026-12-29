#pragma once

#include <string>
#include "User.h"

class OnlineStore;

class Employee : public User
{
protected:
    void MenuSanPham(OnlineStore& store);
    void MenuTraCuuKhachHang(OnlineStore& store);
    void MenuDonHang(OnlineStore& store);
    void MenuTimKiem(const OnlineStore& store);
    void HienThiDanhSachSP(OnlineStore& store);

public:
    Employee();

    std::string GetRole() const override;
    void Menu(OnlineStore& store) override;
};