#pragma once
#include "Date.h"
#include <string>
using namespace std;

class Transaction {
public:
    int id;
    string type;
    int memberId;
    int bookId;
    Date date;

    Transaction(int i, string t, int m, int b, Date d) {
        id = i;
        type = t;
        memberId = m;
        bookId = b;
        date = d;
    }
};
