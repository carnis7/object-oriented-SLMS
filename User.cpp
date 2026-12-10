#include "User.h"
#include "Console.h"
#include "Library.h"
#include <iomanip>
#include <iostream>

User::User(string n, int i, string password) {
    name = n;
    id = i;
    passwordHash = hashPassword(password);
    next = nullptr;
}

bool User::checkPassword(string password) {
    return hashPassword(password) == passwordHash;
}

void User::setPassword(string newPassword) {
    passwordHash = hashPassword(newPassword);
}

string User::hashPassword(string password) {
    unsigned long hash = 5381;
    for (char c : password) {
        hash = ((hash << 5) + hash) + c;
    }
    return to_string(hash);
}

Member::Member(string n, int i, string password) : User(n, i, password) {
    booksIssued = 0;
}

string Member::getRole() {
    return "Library Member";
}

void Member::showMenu(Library& lib) {
    int choice;
    do {
        cout << "\n--- Member Menu (" << name << ") ---" << endl;
        cout << "1. Search books\n2. Borrow book\n3. Return book\n4. Reserve book\n5. My loans\n0. Log out" << endl;
        choice = readInt("Choice: ", 0, 5);

        try {
            if (choice == 1) {
                searchBooks(lib);
            }
            else if (choice == 2) {
                int bookId = readInt("Book ID to borrow: ", 1, 999999);
                Date due = lib.issueBook(id, bookId);
                cout << "  Book issued. Due back on " << due.toString() << "." << endl;
            }
            else if (choice == 3) {
                int bookId = readInt("Book ID to return: ", 1, 999999);
                double fine = lib.returnBook(id, bookId);
                cout << "  Book returned.";
                if (fine > 0) cout << " Late fine: GBP " << fixed << setprecision(2) << fine;
                cout << endl;
            }
            else if (choice == 4) {
                int bookId = readInt("Book ID to reserve: ", 1, 999999);
                int place = lib.reserveBook(id, bookId);
                cout << "  Reserved. You are number " << place << " in the queue." << endl;
            }
            else if (choice == 5) {
                vector<Book*> loans = lib.getLoans(id);
                cout << "\nYour loans (" << loans.size() << "/" << MAX_BOOKS << "):" << endl;
                for (int i = 0; i < (int)loans.size(); i++) {
                    printBook(loans[i]);
                }
            }
        }
        catch (const char* msg) {
            cout << "  Error: " << msg << endl;
        }
    } while (choice != 0);
}

Librarian::Librarian(string n, int i, string password) : User(n, i, password) {
}

string Librarian::getRole() {
    return "Staff Librarian";
}

void Librarian::viewBookList(Library& lib) {
    vector<Book*> books = lib.getAllBooks();
    cout << "\nBook list:" << endl;
    for (int i = 0; i < (int)books.size(); i++) {
        printBook(books[i]);
    }
}

vector<string> Librarian::sendOverdueWarning(Library& lib) {
    vector<string> warnings;
    vector<Book*> overdue = lib.getOverdueBooks();
    for (int i = 0; i < (int)overdue.size(); i++) {
        Book* b = overdue[i];
        Member* mem = lib.findMember(b->borrowerId);
        string fine = to_string(lib.calculateFine(b));
        fine = fine.substr(0, fine.find('.') + 3);
        warnings.push_back("WARNING to " + mem->getName() + " (ID " + to_string(b->borrowerId) + "): \"" + b->title + "\" was due on " + b->dueDate.toString() + ". Fine so far: GBP " + fine);
    }
    return warnings;
}

void Librarian::changePassword(Library& lib, int userId, string newPassword) {
    User* user = lib.findUser(userId);
    if (user == nullptr) throw "User not found.";
    if (newPassword.length() < 6) throw "Password must be at least 6 characters.";
    user->setPassword(newPassword);
}

void Librarian::showMenu(Library& lib) {
    int choice;
    do {
        cout << "\n--- Librarian Menu (" << name << ") ---" << endl;
        cout << "1. Add book\n2. Remove book\n3. Add member\n4. View book list\n5. Send overdue warnings\n6. Change a password\n7. Recent transactions\n8. Move date forward (testing)\n0. Log out" << endl;
        choice = readInt("Choice: ", 0, 8);

        try {
            if (choice == 1) {
                string title = readLine("Title: ");
                int bookId = readInt("Book ID: ", 1, 999999);
                int t = readInt("Type: 1. Standard  2. Short Loan  3. Reference\nChoice: ", 1, 3);
                string type = "Standard";
                if (t == 2) type = "Short Loan";
                if (t == 3) type = "Reference";
                lib.addBook(bookId, title, type);
                cout << "  Book added." << endl;
            }
            else if (choice == 2) {
                int bookId = readInt("Book ID: ", 1, 999999);
                lib.removeBook(bookId);
                cout << "  Book removed." << endl;
            }
            else if (choice == 3) {
                string n = readLine("Name: ");
                int memberId = readInt("Member ID: ", 1, 999999);
                string password = readLine("Password (at least 6 characters): ");
                lib.addMember(n, memberId, password);
                cout << "  Member added." << endl;
            }
            else if (choice == 4) {
                viewBookList(lib);
            }
            else if (choice == 5) {
                vector<string> warnings = sendOverdueWarning(lib);
                cout << "\nOverdue warnings (" << warnings.size() << "):" << endl;
                for (int i = 0; i < (int)warnings.size(); i++) {
                    cout << "  " << warnings[i] << endl;
                }
            }
            else if (choice == 6) {
                int userId = readInt("User ID: ", 1, 999999);
                string password = readLine("New password (at least 6 characters): ");
                changePassword(lib, userId, password);
                cout << "  Password changed." << endl;
            }
            else if (choice == 7) {
                vector<Transaction> recent = lib.getRecentTransactions(10);
                cout << "\nRecent transactions (newest first):" << endl;
                for (int i = 0; i < (int)recent.size(); i++) {
                    cout << "  #" << recent[i].id << " " << recent[i].date.toString() << " " << recent[i].type << " - member " << recent[i].memberId << ", book " << recent[i].bookId << endl;
                }
            }
            else if (choice == 8) {
                int days = readInt("Days to move forward: ", 0, 365);
                lib.advanceDays(days);
                cout << "  Today is now " << lib.getToday().toString() << "." << endl;
            }
        }
        catch (const char* msg) {
            cout << "  Error: " << msg << endl;
        }
    } while (choice != 0);
}
