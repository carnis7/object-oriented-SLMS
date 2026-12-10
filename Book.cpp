#include "Book.h"

Book::Book(int i, string t, string ty) {
    id = i;
    title = t;
    type = ty;
    status = "Available";
    borrowerId = -1;
    next = nullptr;
}

int Book::getLoanPeriodDays() {
    if (type == "Short Loan") {
        return 3;
    }
    else if (type == "Reference") {
        return 0;
    }
    return 14;
}

double Book::getDailyFine() {
    if (type == "Short Loan") {
        return 1.00;
    }
    else if (type == "Reference") {
        return 0;
    }
    return 0.25;
}

bool Book::canBeBorrowed() {
    if (type == "Reference") {
        return false;
    }
    return true;
}
