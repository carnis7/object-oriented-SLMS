#include "Library.h"
#include <iostream>
using namespace std;

int passed = 0;
int failed = 0;

void check(string id, string description, bool result) {
    if (result) {
        cout << "[PASS] " << id << " - " << description << endl;
        passed++;
    }
    else {
        cout << "[FAIL] " << id << " - " << description << endl;
        failed++;
    }
}

void setUp(Library& lib) {
    lib.addLibrarian("Admin", 1, "admin123");
    lib.addMember("Josh", 1001, "password");
    lib.addMember("Alex", 1002, "letmein1");
    lib.addMember("Sam", 1003, "secret12");
    lib.addBook(101, "Vagabond Vol.1", "Standard");
    lib.addBook(103, "Oceans", "Short Loan");
    lib.addBook(104, "Heaven & Earth Photography", "Reference");
    for (int id = 201; id <= 206; id++) {
        lib.addBook(id, "Spare book " + to_string(id), "Standard");
    }
}

int main() {
    Date start(26, 11, 2026);
    cout << "Smart Library - automated test run" << endl << endl;

    {
        Library lib(start);
        setUp(lib);
        bool rejected = false;
        try { lib.addBook(101, "Copy", "Standard"); }
        catch (const char*) { rejected = true; }
        check("TC01", "Duplicate book ID is rejected", rejected);
    }
    {
        Library lib(start);
        setUp(lib);
        bool rejected = false;
        try { lib.addMember("Someone", 1001, "secret12"); }
        catch (const char*) { rejected = true; }
        check("TC02", "Duplicate member ID is rejected", rejected);
    }
    {
        Library lib(start);
        bool shortPassword = false;
        bool emptyName = false;
        try { lib.addMember("Sam", 1003, "123"); }
        catch (const char*) { shortPassword = true; }
        try { lib.addMember("", 1004, "secret12"); }
        catch (const char*) { emptyName = true; }
        check("TC03", "Short password and empty name are rejected", shortPassword && emptyName);
    }
    {
        Library lib(start);
        setUp(lib);
        bool correct = lib.login(1001, "password") != nullptr;
        bool wrongPassword = lib.login(1001, "wrong") == nullptr;
        bool unknownId = lib.login(9999, "password") == nullptr;
        check("TC04", "Login works only with the correct password", correct && wrongPassword && unknownId);
    }
    {
        Library lib(start);
        setUp(lib);
        User* admin = lib.login(1, "admin123");
        User* member = lib.login(1001, "password");
        check("TC05", "Polymorphism: each role reports its own role name",
            admin->getRole() == "Staff Librarian" && member->getRole() == "Library Member");
    }
    {
        Library lib(start);
        setUp(lib);
        Date due = lib.issueBook(1001, 101);
        Book* book = lib.findBook(101);
        check("TC06", "Issuing a standard book gives a 14-day due date and records the borrower",
            due.toString() == "2026-12-10" && book->borrowerId == 1001 &&
            book->status == "On Loan" && lib.findMember(1001)->booksIssued == 1);
    }
    {
        Library lib(start);
        setUp(lib);
        Date due = lib.issueBook(1001, 103);
        check("TC07", "Short loan books are due in 3 days", due.toString() == "2026-11-29");
    }
    {
        Library lib(start);
        setUp(lib);
        bool rejected = false;
        try { lib.issueBook(1001, 104); }
        catch (const char*) { rejected = true; }
        check("TC08", "Reference books cannot be borrowed", rejected);
    }
    {
        Library lib(start);
        setUp(lib);
        lib.issueBook(1001, 101);
        bool rejected = false;
        try { lib.issueBook(1002, 101); }
        catch (const char*) { rejected = true; }
        check("TC09", "A book already on loan cannot be borrowed again", rejected);
    }
    {
        Library lib(start);
        setUp(lib);
        for (int id = 201; id <= 205; id++) {
            lib.issueBook(1001, id);
        }
        bool rejected = false;
        try { lib.issueBook(1001, 206); }
        catch (const char*) { rejected = true; }
        check("TC10", "The 6th loan is refused (limit is 5)", rejected);
    }
    {
        Library lib(start);
        setUp(lib);
        lib.issueBook(1001, 101);
        bool rejected = false;
        try { lib.returnBook(1002, 101); }
        catch (const char*) { rejected = true; }
        check("TC11", "A member cannot return someone else's book",
            rejected && lib.findBook(101)->borrowerId == 1001);
    }
    {
        Library lib(start);
        setUp(lib);
        lib.issueBook(1001, 101);
        lib.advanceDays(14);
        double fine = lib.returnBook(1001, 101);
        check("TC12", "Returning on time gives no fine and makes the book available",
            fine == 0 && lib.findBook(101)->status == "Available" && lib.findMember(1001)->booksIssued == 0);
    }
    {
        Library lib(start);
        setUp(lib);
        lib.issueBook(1001, 101);
        lib.advanceDays(18);
        bool listed = lib.getOverdueBooks().size() == 1;
        double fine = lib.returnBook(1001, 101);
        check("TC13", "Late book appears as overdue and is fined 4 x 0.25 = 1.00",
            listed && fine == 1.00 && lib.getOverdueBooks().size() == 0);
    }
    {
        Library lib(start);
        setUp(lib);
        lib.issueBook(1001, 103);
        lib.advanceDays(5);
        bool rejected = false;
        try { lib.issueBook(1001, 101); }
        catch (const char*) { rejected = true; }
        check("TC14", "A member with an overdue book cannot borrow more", rejected);
    }
    {
        Library lib(start);
        setUp(lib);
        lib.issueBook(1001, 101);
        int first = lib.reserveBook(1002, 101);
        int second = lib.reserveBook(1003, 101);
        lib.returnBook(1001, 101);
        bool held = lib.findBook(101)->status == "Reserved";
        bool otherBlocked = false;
        try { lib.issueBook(1003, 101); }
        catch (const char*) { otherBlocked = true; }
        lib.issueBook(1002, 101);
        check("TC15", "Returned book is held for the first member in the reservation queue",
            first == 1 && second == 2 && held && otherBlocked && lib.findBook(101)->borrowerId == 1002);
    }
    {
        Library lib(start);
        setUp(lib);
        bool availableRejected = false;
        bool ownRejected = false;
        bool twiceRejected = false;
        try { lib.reserveBook(1002, 101); }
        catch (const char*) { availableRejected = true; }
        lib.issueBook(1001, 101);
        try { lib.reserveBook(1001, 101); }
        catch (const char*) { ownRejected = true; }
        lib.reserveBook(1002, 101);
        try { lib.reserveBook(1002, 101); }
        catch (const char*) { twiceRejected = true; }
        check("TC16", "Invalid reservations are rejected", availableRejected && ownRejected && twiceRejected);
    }
    {
        Library lib(start);
        setUp(lib);
        lib.issueBook(1001, 101);
        bool blocked = false;
        try { lib.removeBook(101); }
        catch (const char*) { blocked = true; }
        lib.removeBook(103);
        check("TC17", "A book on loan cannot be removed; an available one can",
            blocked && lib.findBook(103) == nullptr);
    }
    {
        Library lib(start);
        setUp(lib);
        vector<Book*> results = lib.searchByTitle("vAgAbOnD");
        check("TC18", "Title search ignores capital letters",
            results.size() == 1 && results[0]->id == 101 && lib.searchByTitle("zzz").size() == 0);
    }
    {
        Library lib(start);
        setUp(lib);
        lib.issueBook(1001, 101);
        lib.returnBook(1001, 101);
        vector<Transaction> recent = lib.getRecentTransactions(5);
        check("TC19", "Transaction history is newest first",
            recent.size() == 2 && recent[0].type == "Return" && recent[1].type == "Issue");
    }
    {
        bool newYear = Date(25, 12, 2026).addDays(14).toString() == "2027-01-08";
        bool leapDay = Date(28, 2, 2028).addDays(1).toString() == "2028-02-29";
        bool invalid = !Date::isValid(30, 2, 2026);
        check("TC20", "Dates roll over months and years, and 30 Feb is invalid", newYear && leapDay && invalid);
    }
    {
        Library lib(start);
        setUp(lib);
        Librarian* admin = (Librarian*)lib.login(1, "admin123");
        lib.issueBook(1001, 103);
        bool noneYet = admin->sendOverdueWarning(lib).size() == 0;
        lib.advanceDays(5);
        vector<string> warnings = admin->sendOverdueWarning(lib);
        check("TC21", "Overdue warning names the member and the late book",
            noneYet && warnings.size() == 1 &&
            warnings[0].find("Josh") != string::npos && warnings[0].find("Oceans") != string::npos);
    }
    {
        Library lib(start);
        setUp(lib);
        Librarian* admin = (Librarian*)lib.login(1, "admin123");
        bool tooShort = false;
        try { admin->changePassword(lib, 1001, "abc"); }
        catch (const char*) { tooShort = true; }
        admin->changePassword(lib, 1001, "newpass99");
        check("TC22", "Librarian can change a password; the old one stops working",
            tooShort && lib.login(1001, "newpass99") != nullptr && lib.login(1001, "password") == nullptr);
    }

    cout << endl << passed << " passed, " << failed << " failed" << endl;
    return 0;
}
