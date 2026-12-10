<p>This is a Smart Library Management System which incorporates key object oriented programming principles.</p>

<hr>
<p>Link to Demonstration Video:</p>
<a>https://drive.google.com/file/d/11mGRwL425XHuzHC-T_JXXWib915tFEKL/view?usp=sharing</a>

<h2><b>Pseudocode</b></h2>

<p>The SMLS will have 8 main operations:</p>

<h3><b>Login</b></h3>
<pre>
INPUT user ID and password
FIND the user with that ID
IF the user exists AND the password is correct THEN
    IF the user is a librarian THEN
        SHOW the librarian menu
    ELSE
        SHOW the member menu
    END IF
ELSE
    SHOW "Invalid ID or password"
END IF
</pre>

<hr>

<h3><b>Add book</b></h3>
<pre>
INPUT book ID, title and category
IF the ID is already used THEN
    SHOW "A book with this ID already exists"
ELSE
    CREATE the book with the chosen category
    ADD the book to the start of the book list
END IF
</pre>

<hr>

<h3><b>Remove book</b></h3>
<pre>
INPUT book ID
FIND the book with that ID
IF the book does not exist THEN
    SHOW "Book not found"
ELSE IF the book is on loan or reserved THEN
    SHOW "Cannot remove this book"
ELSE
    REMOVE the book from the list
END IF
</pre>

<hr>

<h3><b>Issue book</b></h3>
<pre>
INPUT member ID and book ID
IF the book is a reference book THEN
    SHOW "This book cannot be borrowed"
ELSE IF the member already has 5 books THEN
    SHOW "Loan limit reached"
ELSE IF the member has an overdue book THEN
    SHOW "Return overdue books first"
ELSE IF the book is on loan THEN
    SHOW "Book is on loan, you can reserve it"
ELSE IF the book is held for a different member THEN
    SHOW "Book is reserved for someone else"
ELSE
    SET due date to today plus the book's loan period
    MARK the book as on loan to this member
    ADD 1 to the member's loan count
    RECORD the transaction
    SHOW the due date
END IF
</pre>

<hr>

<h3><b>Return book</b></h3>
<pre>
INPUT member ID and book ID
IF the book is not on loan to this member THEN
    SHOW "This book is not on loan to you"
ELSE
    CALCULATE the fine
    IF someone has reserved the book THEN
        HOLD the book for the first member in the queue
    ELSE
        MARK the book as available
    END IF
    SUBTRACT 1 from the member's loan count
    RECORD the transaction
    SHOW the fine, if there is one
END IF
</pre>

<hr>

<h3><b>Reserve book</b></h3>
<pre>
INPUT member ID and book ID
IF the book is available THEN
    SHOW "Book is available, borrow it instead"
ELSE IF the member already has this book or has reserved it THEN
    SHOW "You already have or have reserved this book"
ELSE
    ADD the member to the back of the book's reservation queue
    RECORD the transaction
    SHOW the member's place in the queue
END IF
</pre>

<hr>

<h3><b>Calculating a fine</b></h3>
<pre>
SET days late to the number of days between the due date and today
IF days late is more than 0 THEN
    SET fine to days late multiplied by the book's daily fine
ELSE
    SET fine to 0
END IF
RETURN fine
</pre>

<h3><b>Overdue Report</b></h3>
<pre>
FOR EACH book in the book list
    IF the book is on loan AND its due date has passed THEN
        SHOW the book, its borrower, its due date and its fine
    END IF
END FOR
</pre>

<hr>

<h2><b>Requirements:</b></h2>

<h3><b>Functional requirements</b></h3>

<p><i>FR01 Add book</i> – A librarian can add a book with a unique ID. (TC01)</p>
<p><i>FR02 Remove book</i> – A librarian can remove a book that is not on loan or reserved. (TC17)</p>
<p><i>FR03 Add member</i> – A librarian can add a member with a unique ID and a password of at least 6 characters. (TC02, TC03)</p>
<p><i>FR04 Login</i> – Users log in with an ID and password and see the menu for their role. (TC04, TC05, MT08)</p>
<p><i>FR05 View catalogue</i> – Anyone can see every book and whether it is available. (MT05)</p>
<p><i>FR06 Search</i> – Anyone can search for a book by ID or title. (TC18)</p>
<p><i>FR07 Borrow book</i> – A member can borrow an available book and is given a due date. (TC06, TC07, TC09)</p>
<p><i>FR08 Loan limit</i> – A member can borrow up to 5 books at once. (TC10)</p>
<p><i>FR09 Overdue block</i> – A member with an overdue book cannot borrow another. (TC14)</p>
<p><i>FR10 Reference books</i> – Reference books cannot be borrowed or reserved. (TC08)</p>
<p><i>FR11 Return book</i> – A member can only return their own books and pays a fine if late. (TC11, TC12, TC13)</p>
<p><i>FR12 Reserve book</i> – A member can reserve a book that is on loan, and reservations are served in order. (TC15, TC16)</p>
<p><i>FR13 My loans</i> – A member can see their loans and due dates. (MT06)</p>
<p><i>FR14 Overdue report</i> – A librarian can see all overdue books, who has them and the fine owed. (TC13, MT07)</p>
<p><i>FR15 Transaction history</i> – Every borrow, return and reservation is recorded. (TC19)</p>
<p><i>FR16 Change date</i> – A librarian can move the date forward to test due dates and fines. (TC13, TC20, MT07)</p>

<hr>

<h3><b>Non-functional requirements</b></h3>

<p><i>NFR01 Security</i> – Passwords are stored as a hash, never as plain text. (TC04, MT04)</p>
<p><i>NFR02 Robustness</i> – Wrong input never crashes the program. (MT01, MT02, MT03)</p>
<p><i>NFR03 Maintainability</i> – Each class has its own header and source file. (Code review)</p>
<p><i>NFR04 Testability</i> – The main logic can be tested automatically. (TC01–TC20)</p>
<p><i>NFR05 Portability</i> – The code uses standard C++17 and compiles with no warnings. (Build log)</p>
<p><i>NFR06 Usability</i> – Error messages explain what went wrong. (MT01–MT04)</p>
<p><i>NFR07 Reliability</i> – No memory is leaked. (Code review)</p>
<p><i>NFR08 Performance</i> – Every action responds instantly. (MT05)</p>

<hr>
