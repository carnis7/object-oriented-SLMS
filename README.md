<p>This is a Smart Library Management System which incorporates key object oriented programming principles.</p>

<hr>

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
