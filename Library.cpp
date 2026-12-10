#include "Library.h"

Library::Library(Date startDate) {
    bookHead = nullptr;
    userHead = nullptr;
    today = startDate;
}

Library::~Library() {
    Book* b = bookHead;
    while (b != nullptr) {
        Book* nextBook = b->next;
        delete b;
        b = nextBook;
    }
    User* u = userHead;
    while (u != nullptr) {
        User* nextUser = u->next;
        delete u;
        u = nextUser;
    }
}

void Library::addBook(int id, string title, string type) {
    if (id <= 0) throw "Book ID must be a positive number.";
    if (title == "") throw "Title cannot be empty.";
    if (type != "Standard" && type != "Short Loan" && type != "Reference") throw "Type must be Standard, Short Loan or Reference.";
    if (findBook(id) != nullptr) throw "A book with that ID already exists.";

    Book* newBook = new Book(id, title, type);
    if (bookHead == nullptr) {
        bookHead = newBook;
    }
    else {
        Book* temp = bookHead;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newBook;
    }
}

void Library::removeBook(int id) {
    Book* temp = bookHead;
    Book* prev = nullptr;
    while (temp != nullptr) {
        if (temp->id == id) {
            if (temp->status != "Available" || !temp->reservations.empty()) {
                throw "Cannot remove a book that is on loan or reserved.";
            }
            if (prev == nullptr) bookHead = temp->next;
            else prev->next = temp->next;
            delete temp;
            return;
        }
        prev = temp;
        temp = temp->next;
    }
    throw "Book not found.";
}

Book* Library::findBook(int id) {
    Book* temp = bookHead;
    while (temp != nullptr) {
        if (temp->id == id) return temp;
        temp = temp->next;
    }
    return nullptr;
}

vector<Book*> Library::searchByTitle(string text) {
    vector<Book*> results;
    for (int i = 0; i < (int)text.length(); i++) text[i] = (char)tolower(text[i]);

    Book* temp = bookHead;
    while (temp != nullptr) {
        string title = temp->title;
        for (int i = 0; i < (int)title.length(); i++) title[i] = (char)tolower(title[i]);
        if (title.find(text) != string::npos) results.push_back(temp);
        temp = temp->next;
    }
    return results;
}

vector<Book*> Library::getAllBooks() {
    vector<Book*> books;
    Book* temp = bookHead;
    while (temp != nullptr) {
        books.push_back(temp);
        temp = temp->next;
    }
    return books;
}

void Library::addMember(string name, int id, string password) {
    if (name == "") throw "Name cannot be empty.";
    if (id <= 0) throw "ID must be a positive number.";
    if (password.length() < 6) throw "Password must be at least 6 characters.";
    if (findUser(id) != nullptr) throw "A user with that ID already exists.";

    User* newUser = new Member(name, id, password);
    newUser->next = userHead;
    userHead = newUser;
}

void Library::addLibrarian(string name, int id, string password) {
    if (findUser(id) != nullptr) throw "A user with that ID already exists.";

    User* newUser = new Librarian(name, id, password);
    newUser->next = userHead;
    userHead = newUser;
}

User* Library::findUser(int id) {
    User* temp = userHead;
    while (temp != nullptr) {
        if (temp->getId() == id) return temp;
        temp = temp->next;
    }
    return nullptr;
}

Member* Library::findMember(int id) {
    return dynamic_cast<Member*>(findUser(id));
}

User* Library::login(int id, string password) {
    User* user = findUser(id);
    if (user != nullptr && user->checkPassword(password)) {
        return user;
    }
    return nullptr;
}

Date Library::issueBook(int memberId, int bookId) {
    Member* mem = findMember(memberId);
    if (mem == nullptr) throw "Member not found.";
    Book* book = findBook(bookId);
    if (book == nullptr) throw "Book not found.";

    if (!book->canBeBorrowed()) throw "This is a reference book and cannot be borrowed.";
    if (mem->booksIssued >= MAX_BOOKS) throw "Loan limit of 5 books reached.";

    vector<Book*> loans = getLoans(memberId);
    for (int i = 0; i < (int)loans.size(); i++) {
        if (loans[i]->dueDate.isBefore(today)) throw "Please return your overdue books first.";
    }

    if (book->status == "On Loan") throw "This book is on loan. You can reserve it instead.";
    if (book->status == "Reserved") {
        if (book->reservations.front() != memberId) throw "This book is being held for another member.";
        book->reservations.pop();
    }

    book->status = "On Loan";
    book->borrowerId = memberId;
    book->dueDate = today.addDays(book->getLoanPeriodDays());
    mem->booksIssued++;
    history.push(Transaction((int)history.size() + 1, "Issue", memberId, bookId, today));
    return book->dueDate;
}

double Library::returnBook(int memberId, int bookId) {
    Member* mem = findMember(memberId);
    if (mem == nullptr) throw "Member not found.";
    Book* book = findBook(bookId);
    if (book == nullptr) throw "Book not found.";
    if (book->status != "On Loan" || book->borrowerId != memberId) throw "This book is not on loan to you.";

    double fine = calculateFine(book);
    book->borrowerId = -1;
    if (book->reservations.empty()) book->status = "Available";
    else book->status = "Reserved";
    mem->booksIssued--;
    history.push(Transaction((int)history.size() + 1, "Return", memberId, bookId, today));
    return fine;
}

int Library::reserveBook(int memberId, int bookId) {
    if (findMember(memberId) == nullptr) throw "Member not found.";
    Book* book = findBook(bookId);
    if (book == nullptr) throw "Book not found.";
    if (!book->canBeBorrowed()) throw "Reference books cannot be reserved.";
    if (book->status == "Available") throw "This book is available. Borrow it instead.";
    if (book->borrowerId == memberId) throw "You already have this book.";

    queue<int> temp = book->reservations;
    while (!temp.empty()) {
        if (temp.front() == memberId) throw "You have already reserved this book.";
        temp.pop();
    }

    book->reservations.push(memberId);
    history.push(Transaction((int)history.size() + 1, "Reserve", memberId, bookId, today));
    return (int)book->reservations.size();
}

double Library::calculateFine(Book* book) {
    if (book->status != "On Loan") return 0;
    int daysLate = book->dueDate.daysUntil(today);
    if (daysLate > 0) {
        return daysLate * book->getDailyFine();
    }
    return 0;
}

vector<Book*> Library::getLoans(int memberId) {
    vector<Book*> loans;
    Book* temp = bookHead;
    while (temp != nullptr) {
        if (temp->status == "On Loan" && temp->borrowerId == memberId) loans.push_back(temp);
        temp = temp->next;
    }
    return loans;
}

vector<Book*> Library::getOverdueBooks() {
    vector<Book*> overdue;
    Book* temp = bookHead;
    while (temp != nullptr) {
        if (temp->status == "On Loan" && temp->dueDate.isBefore(today)) overdue.push_back(temp);
        temp = temp->next;
    }
    return overdue;
}

vector<Transaction> Library::getRecentTransactions(int count) {
    vector<Transaction> recent;
    stack<Transaction> temp = history;
    while (!temp.empty() && (int)recent.size() < count) {
        recent.push_back(temp.top());
        temp.pop();
    }
    return recent;
}

void Library::advanceDays(int days) {
    if (days < 0) throw "The date cannot go backwards.";
    today = today.addDays(days);
}
