#pragma once
#include <string>
#include <vector>
using namespace std;

class Library;

const int MAX_BOOKS = 5;

class User {
protected:
    string name;
    int id;
    string passwordHash;

public:
    User* next;

    User(string n, int i, string password);
    virtual ~User() {}

    string getName() { return name; }
    int getId() { return id; }
    bool checkPassword(string password);
    void setPassword(string newPassword);

    virtual string getRole() = 0;
    virtual void showMenu(Library& lib) = 0;

    static string hashPassword(string password);
};

class Member : public User {
public:
    int booksIssued;

    Member(string n, int i, string password);
    string getRole() override;
    void showMenu(Library& lib) override;
};

class Librarian : public User {
public:
    Librarian(string n, int i, string password);
    string getRole() override;
    void showMenu(Library& lib) override;

    void viewBookList(Library& lib);
    vector<string> sendOverdueWarning(Library& lib);
    void changePassword(Library& lib, int userId, string newPassword);
};
