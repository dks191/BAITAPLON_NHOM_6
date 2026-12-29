#pragma once

#include <string>
#include "User.h"

class Employee : public User {
public:
    Employee();
    std::string GetRole() const override;
    void Menu(OnlineStore& store) override;

protected:
    void MenuSanPham(OnlineStore& store);
    void MenuDonHang(OnlineStore& store);
};
