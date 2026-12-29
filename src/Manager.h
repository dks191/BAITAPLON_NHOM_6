#pragma once

#include <string>
#include "Employee.h"

class OnlineStore;

class Manager : public Employee
{
private:
    void MenuThongKe(OnlineStore& store);
    void MenuNhapHang(OnlineStore& store);
    void MenuKhachHang(OnlineStore& store);

public:
    Manager();

    std::string GetRole() const override;
    void Menu(OnlineStore& store) override;
};