# Library Management System

A console-based Library Management System written in C++ that handles book inventory and student records, supports book issuing and returning, and calculates late fines — all persisted to binary files on disk.

---

## What It Does

The system has two access levels:

**Main Menu (anyone)**
- Issue a book to a student
- Accept a book return and calculate any fine

**Administrator Menu**
- Add, view, update, and delete student records
- Add, view, update, and delete book records

Data is stored in two binary files — `book.dat` and `student.dat` — so records survive between runs of the program.

---

## How to Compile and Run

```bash
g++ library.cpp -o library
./library          # Linux / macOS
library.exe        # Windows
```

No external libraries needed. Standard C++11 or later.

---

## Project Structure

```
Library_Management_System/
└── library.cpp       # Single-file implementation
```

When the program runs, it creates two data files in the same directory:

| File | Contents |
|------|----------|
| `book.dat` | Binary records of all books |
| `student.dat` | Binary records of all students |

---

## OOP Concepts Used

This project is a practical demonstration of Object-Oriented Programming in C++. Here is exactly how each concept shows up in the code.

---

### 1. Classes and Objects

Two classes model the real-world entities in a library:

```cpp
class Book {
    char bno[6];
    char bname[50];
    char aname[20];
public:
    void createBook();
    void showBook() const;
    // ...
};

class Student {
    char admno[6];
    char name[20];
    char stbno[6];   // book number currently issued
    int token;       // 0 = no book issued, 1 = book issued
public:
    void createStudent();
    void showStudent() const;
    // ...
};
```

A **class** is a blueprint. An **object** is a concrete instance of that blueprint. Everywhere in the code you see `Book bk;` or `Student st;` — those are objects being created and used.

---

### 2. Encapsulation

Encapsulation means bundling data and the functions that operate on that data together inside a class, and restricting direct access to the data from outside.

All data members in both classes are **private** by default (since no access specifier is written before them, C++ classes default to private):

```cpp
class Book {
    char bno[6];      // private — nobody outside can touch this directly
    char bname[50];
    char aname[20];
public:
    // only these methods can access the private data
    void createBook();
    void showBook() const;
    const char* retBno() const;
};
```

This means no function outside the `Book` class can do `bk.bno` — it must go through `bk.retBno()`. The data is protected, and only controlled access is allowed.

---

### 3. Data Abstraction

Abstraction means hiding the internal implementation and only exposing what the outside world needs to know.

The getter methods are a perfect example:

```cpp
const char* retBno()   const { return bno;   }
const char* retAdmno() const { return admno;  }
const char* retStbno() const { return stbno;  }
int         retToken() const { return token;  }
```

The calling code doesn't need to know that `bno` is a `char[6]` internally. It just calls `retBno()` and gets the book number back. The internal representation is completely hidden — if you changed `bno` to a `std::string` tomorrow, the calling code wouldn't need to change at all.

---

### 4. const Correctness

Functions that only read data and promise not to modify the object are marked `const`:

```cpp
void showBook()        const;
void showStudent()     const;
void report()          const;
const char* retBno()   const;
int retToken()         const;
```

The `const` after the closing parenthesis tells the compiler "this function will not modify any member variable." This is important because:

- It prevents accidental modification of data in read-only contexts
- It allows these functions to be called on `const` objects
- It communicates intent clearly — a reader can see immediately that `showBook()` is a display-only function

In contrast, functions like `createBook()`, `modifyBook()`, `addToken()` are non-`const` because they genuinely need to change the object's state.

---

### 5. Member Functions Grouped by Responsibility

Each class owns the operations that naturally belong to it:

| Class | Its responsibilities |
|-------|---------------------|
| `Book` | Create itself, display itself, modify itself, report a summary row |
| `Student` | Create itself, display itself, modify itself, track which book is issued |

The free functions (`bookIssue()`, `bookDeposit()`, `deleteBook()`, etc.) handle the higher-level orchestration — opening files, coordinating between a `Student` and a `Book` — but the actual data manipulation happens inside the class methods.

---

## Other C++ Concepts Used

### Binary File I/O

This is the backbone of the entire system. Instead of text files, records are written as raw binary using `fstream`:

```cpp
// Writing a record
fp.open("book.dat", ios::out | ios::app | ios::binary);
fp.write((char*)&bk, sizeof(Book));

// Reading records one by one
fp.open("book.dat", ios::in | ios::binary);
while (fp.read((char*)&bk, sizeof(Book))) {
    // process each book
}
```

`sizeof(Book)` gives the exact number of bytes the `Book` object occupies in memory. `write()` dumps those raw bytes to the file. `read()` loads them back. This is faster than text parsing and keeps the record size fixed, which is what makes in-place modification possible.

**Why binary?** Because all records are the same size (`sizeof(Book)` or `sizeof(Student)`), we can calculate exactly where any record starts in the file and jump straight to it. With text files where every record is a different length, you can't do that.

---

### In-Place Record Modification with `seekp()`

Updating a record without rewriting the whole file is one of the more interesting tricks here:

```cpp
while (fp.read((char*)&bk, sizeof(Book)) && found == 0) {
    if (strcmp(bk.retBno(), n) == 0) {
        bk.modifyBook();                              // update the in-memory object
        int pos = -1 * static_cast<int>(sizeof(bk)); // step back one record
        fp.seekp(pos, ios::cur);                      // move the write pointer back
        fp.write((char*)&bk, sizeof(Book));           // overwrite exactly that record
        found = 1;
    }
}
```

After `read()` advances past a record, `seekp()` moves the write pointer backwards by exactly one record size (`ios::cur` means "relative to current position"). Then `write()` overwrites precisely that slot. No other records are touched.

---

### Temp File Pattern for Deletion

You can't delete a record from the middle of a binary file the way you'd delete a line from a text document. The standard workaround is the **temp file pattern**:

```cpp
fstream fp;   fp.open("student.dat", ios::in | ios::binary);
fstream fp2;  fp2.open("temp.dat",   ios::out | ios::binary);

while (fp.read((char*)&st, sizeof(Student))) {
    if (strcmp(st.retAdmno(), n) != 0) {  // copy everyone EXCEPT the target
        fp2.write((char*)&st, sizeof(Student));
    }
}

fp.close(); fp2.close();
remove("student.dat");          // delete original
rename("temp.dat", "student.dat"); // temp becomes the new original
```

Every record except the one being deleted is copied to a temp file. The original is then deleted and the temp file is renamed to take its place. Simple and reliable.

---

### C-String Operations

Since the data members use `char` arrays instead of `std::string` (a requirement for writing objects directly to binary files — `std::string` contains internal pointers that don't survive file writes), C-string functions from `<cstring>` are used throughout:

```cpp
strcmp(bk.retBno(), n)       // compare two char arrays for equality
strncpy(stbno, t, 5);        // safely copy up to 5 characters
stbno[5] = '\0';             // always null-terminate manually after strncpy
```

`strncpy` with a manual null terminator is used instead of `strcpy` to prevent buffer overflow — copying more characters than the destination array can hold.

---

### `static_cast` for Type Safety

```cpp
int pos = -1 * static_cast<int>(sizeof(bk));
fp.seekp(pos, ios::cur);
```

`sizeof()` returns a `size_t`, which is an unsigned type. Multiplying it by `-1` would produce a very large positive number due to unsigned overflow. The `static_cast<int>` converts it to a signed integer first, so the negative offset works correctly.

---

### Formatted Console Output with `<iomanip>`

```cpp
cout << left << setw(15) << bno << setw(30) << bname << setw(30) << aname << "\n";
```

`left` sets left-alignment. `setw(n)` reserves exactly `n` characters for the next value, padding with spaces if shorter. This is what makes the list views look like a proper table with aligned columns.

---

### ANSI Escape Codes for Screen Clearing

```cpp
void clearScreen() {
    cout << "\033[2J\033[1;1H";
}
```

`\033[2J` erases the entire terminal screen. `\033[1;1H` moves the cursor to the top-left corner (row 1, column 1). This is a standard ANSI terminal escape sequence and works on Linux, macOS, and Windows terminals that support ANSI codes.

---

### Menu-Driven Interface with do-while and switch

The entire UI is built from nested `do-while` loops and `switch` statements:

```cpp
do {
    // display menu options
    cin >> choice;
    switch (choice) {
        case '1': bookIssue(); break;
        case '2': bookDeposit(); break;
        case '3': adminMenu(); break;
        case '4': exit(0); break;
    }
} while (choice != '4');
```

The `do-while` ensures the menu is always shown at least once before checking whether to exit. Notice the main menu reads `choice` as a `char` (so `case '1'` not `case 1`), while the admin menu reads it as an `int`. Both work, just different conventions.

---

### Fine Calculation Logic

```cpp
cout << "Days since issue: ";
cin >> day;
if (day > 15) {
    fine = (day - 15) * 1;   // Rs 1 per day after the 15-day free window
    cout << "Fine Applicable: " << fine << " Rs\n";
}
```

Students get 15 days free. Every day beyond that costs Rs 1. Simple but complete business logic.

---

## How the Book Issue / Return Flow Works

**Issuing a book:**
1. Enter student admission number → system finds the student record
2. Check `token` — if it's `1`, the student already has a book out (only one at a time allowed)
3. Enter book number → system confirms the book exists
4. Sets `token = 1` and stores the book number in `stbno` on the student record
5. Writes the updated student record back in-place

**Returning a book:**
1. Enter student admission number → system finds the student record
2. Check `token` — if it's `0`, nothing is currently issued
3. Displays the book that was issued using `stbno`
4. Takes the number of days since issue → calculates fine if over 15 days
5. Sets `token = 0` and clears `stbno`
6. Writes the updated student record back in-place

---

## Limitations and Possible Improvements

**One book per student** — The `token` field is a simple 0/1 flag. Extending this to allow multiple books would require changing `stbno` to an array or linked structure.

**No authentication** — The administrator menu is accessible to anyone. Adding a password check before entering admin mode would be straightforward.

**Linear search** — Every lookup scans the entire file from the beginning. For small datasets this is fine, but an index structure would speed things up significantly with large libraries.

**`std::string` vs `char` arrays** — Using `char` arrays is necessary here to safely write objects to binary files, but it limits string lengths and requires careful null-termination. A modern approach would separate the persistence layer from the data model.

**Platform-specific screen clear** — The ANSI escape code for `clearScreen()` works on most terminals but not on older Windows `cmd.exe`. A `system("cls")` / `system("clear")` approach or a conditional compile would be more portable.
