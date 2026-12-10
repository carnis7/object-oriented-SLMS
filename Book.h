#pragma once
#include "Date.h"
#include <queue>
#include <string>
using namespace std;

class Book {
public:
    int id;
    string title;
    string type;
    string status;
    int borrowerId;
    Date dueDate;
    queue<int> reservations;
    Book* next;

    Book(int i, string t, string ty);

    int getLoanPeriodDays();
    double getDailyFine();
    bool canBeBorrowed();
};
