#pragma once

#include <string>

class OnlineStore;

// Lop co so truu tuong cho nguoi dung (da hinh)
class User
{
protected:
    std::string ma;
    std::string ten;

public:
    User();
    User(const std::string& ma, const std::string& ten);
    virtual ~User() = default;

    std::string GetMa() const;
    std::string GetTen() const;
    void SetTen(const std::string& tenMoi);

    virtual std::string GetRole() const = 0;
    virtual void Menu(OnlineStore& store) = 0;
};
