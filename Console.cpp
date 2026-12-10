#include "Console.h"
#include <cstdlib>
#include <iomanip>
#include <iostream>

int readInt(string prompt, int min, int max) {
    int num;
    while (true) {
        cout << prompt;
        cin >> num;
        if (cin.eof()) exit(0);
        if (cin.fail() || num < min || num > max) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "  Please enter a whole number from " << min << " to " << max << "." << endl;
        }
        else {
            cin.ignore(1000, '\n');
            return num;
        }
    }
}

string readLine(string prompt) {
    string text;
    while (true) {
        cout << prompt;
        if (!getline(cin, text)) exit(0);
        if (text != "") return text;
        cout << "  This field cannot be empty." << endl;
    }
}

void printBook(Book* book) {
    cout << "  [" << book->id << "] " << left << setw(30) << book->title << " | " << setw(10) << book->type << " | " << book->status;
    if (book->status == "On Loan") {
        cout << " (due " << book->dueDate.toString() << ")";
    }
    cout << endl;
}

void searchBooks(Library& lib) {
    int choice = readInt("1. Search by ID\n2. Search by title\nChoice: ", 1, 2);
    if (choice == 1) {
        int id = readInt("Book ID: ", 1, 999999);
        Book* book = lib.findBook(id);
        if (book != nullptr) printBook(book);
        else cout << "  No book with that ID." << endl;
    }
    else {
        string text = readLine("Title contains: ");
        vector<Book*> results = lib.searchByTitle(text);
        if (results.size() == 0) cout << "  No matching books." << endl;
        for (int i = 0; i < (int)results.size(); i++) {
            printBook(results[i]);
        }
    }
}
