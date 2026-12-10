#pragma once
#include "Book.h"
#include "Date.h"
#include "Transaction.h"
#include "User.h"
#include <stack>
#include <string>
#include <vector>
using namespace std;

class Library {
private:
    Book* bookHead;
    User* userHead;
    stack<Transaction> history;
    Date today;

public:
    Library(Date startDate);
    ~Library();

    void addBook(int id, string title, string type);
    void removeBook(int id);
    Book* findBook(int id);
    vector<Book*> searchByTitle(string text);
    vector<Book*> getAllBooks();

    void addMember(string name, int id, string password);
    void addLibrarian(string name, int id, string password);
    User* findUser(int id);
    Member* findMember(int id);
    User* login(int id, string password);

    Date issueBook(int memberId, int bookId);
    double returnBook(int memberId, int bookId);
    int reserveBook(int memberId, int bookId);
    double calculateFine(Book* book);
    vector<Book*> getLoans(int memberId);
    vector<Book*> getOverdueBooks();
    vector<Transaction> getRecentTransactions(int count);

    Date getToday() { return today; }
    void advanceDays(int days);
};
