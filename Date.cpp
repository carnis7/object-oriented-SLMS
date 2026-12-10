#define _CRT_SECURE_NO_WARNINGS
#include "Date.h"
#include <ctime>

Date::Date(int d, int m, int y) {
    day = d;
    month = m;
    year = y;
}

Date Date::today() {
    time_t now = time(0);
    tm* t = localtime(&now);
    return Date(t->tm_mday, t->tm_mon + 1, t->tm_year + 1900);
}

bool Date::isValid(int d, int m, int y) {
    int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0) {
        daysInMonth[1] = 29;
    }
    if (m < 1 || m > 12 || d < 1 || d > daysInMonth[m - 1]) {
        return false;
    }
    return true;
}

Date Date::addDays(int days) const {
    tm t = {};
    t.tm_mday = day + days;
    t.tm_mon = month - 1;
    t.tm_year = year - 1900;
    t.tm_hour = 12;
    mktime(&t);
    return Date(t.tm_mday, t.tm_mon + 1, t.tm_year + 1900);
}

int Date::daysUntil(Date other) const {
    tm a = {};
    a.tm_mday = day;
    a.tm_mon = month - 1;
    a.tm_year = year - 1900;
    a.tm_hour = 12;

    tm b = {};
    b.tm_mday = other.day;
    b.tm_mon = other.month - 1;
    b.tm_year = other.year - 1900;
    b.tm_hour = 12;

    double seconds = difftime(mktime(&b), mktime(&a));
    return (int)(seconds / 86400 + 0.5);
}

bool Date::isBefore(Date other) const {
    return daysUntil(other) > 0;
}

string Date::toString() const {
    string d = to_string(day);
    string m = to_string(month);
    if (day < 10) d = "0" + d;
    if (month < 10) m = "0" + m;
    return to_string(year) + "-" + m + "-" + d;
}
