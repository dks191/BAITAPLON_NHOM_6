#pragma once

#include <string>
#include "Employee.h"

class Manager : public Employee {
public:
    Manager();
    std::string GetRole() const override;
    void Menu(OnlineStore& store) override;

private:
    void MenuThongKe(OnlineStore& store);
    void MenuNhapHang(OnlineStore& store);
    void MenuKhachHang(OnlineStore& store);
};
