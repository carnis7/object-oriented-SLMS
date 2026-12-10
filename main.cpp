#include "Console.h"
#include "Library.h"
#include <iostream>
using namespace std;

int main() {
    Library lib(Date::today());
    int choice;

    lib.addLibrarian("Staff_Admin", 1, "admin123");
    lib.addMember("josh", 1001, "password");
    lib.addMember("alex", 1002, "letmein1");
    lib.addBook(101, "Vagabond Vol.1", "Standard");
    lib.addBook(102, "I, Robot", "Standard");
    lib.addBook(103, "Oceans", "Short Loan");
    lib.addBook(104, "Heaven & Earth Photography", "Reference");
    lib.addBook(105, "World War Z", "Standard");
    lib.addBook(106, "Marvel's Punisher", "Short Loan");

    do {
        cout << "\n>>> Smart Library Management System <<<  (Today: " << lib.getToday().toString() << ")" << endl;
        cout << "1. Log in\n2. View books\n3. Search books\n0. Exit" << endl;
        choice = readInt("Choice: ", 0, 3);

        if (choice == 1) {
            int id = readInt("User ID: ", 1, 999999);
            string password = readLine("Password: ");
            User* user = lib.login(id, password);
            if (user != nullptr) {
                cout << "Welcome, " << user->getName() << " [" << user->getRole() << "]" << endl;
                user->showMenu(lib);
            }
            else {
                cout << "Invalid ID or password." << endl;
            }
        }
        else if (choice == 2) {
            vector<Book*> books = lib.getAllBooks();
            cout << "\nBooks:" << endl;
            for (int i = 0; i < (int)books.size(); i++) {
                printBook(books[i]);
            }
        }
        else if (choice == 3) {
            searchBooks(lib);
        }
    } while (choice != 0);

    cout << "Goodbye!" << endl;
    return 0;
}
