#pragma once

#include <iostream>
#include <string>

class Date
{
private:
    int ngay;
    int thang;
    int nam;

public:
    Date();
    Date(int ngay, int thang, int nam);
    Date(const std::string& chuoiNgay);

    void setnew(int ngay, int thang, int nam);
    static bool hople(int ngay, int thang, int nam);
    bool hople() const;

    bool operator==(const Date& other) const;
    bool operator<(const Date& other) const;
    bool operator<=(const Date& other) const;

    friend std::ostream& operator<<(std::ostream& out, const Date& date);
    friend std::istream& operator>>(std::istream& in, Date& date);
};
