#pragma once
#include <string>
using namespace std;

class Date {
public:
    int day;
    int month;
    int year;

    Date(int d = 1, int m = 1, int y = 2026);

    static Date today();
    static bool isValid(int d, int m, int y);

    Date addDays(int days) const;
    int daysUntil(Date other) const;
    bool isBefore(Date other) const;
    string toString() const;
};
