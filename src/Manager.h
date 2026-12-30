#pragma once

#include <string>
#include "User.h"

class OnlineStore;

// Manager ke thua truc tiep tu User (da bo lop Employee)
class Manager : public User
{
private:
    void MenuSanPham(OnlineStore& store);
    void MenuKhachHang(OnlineStore& store);
    void MenuNhapHang(OnlineStore& store);
    void MenuThongKe(OnlineStore& store);

public:
    Manager();

    std::string GetRole() const override;
    void Menu(OnlineStore& store) override;
};
