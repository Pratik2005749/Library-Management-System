#include <iostream>
#include <iomanip>
#include <fstream>
#include <cstring>
#include <cstdlib>

using namespace std;

void clearScreen() {
    cout << "\033[2J\033[1;1H";
}

void pauseScreen() {
    cout << "\nPress Enter to continue...";
    cin.ignore(10000, '\n');
    cin.get();
}

class Book {
    char bno[6];
    char bname[50];
    char aname[20];

public:
    void createBook() {
        cout << "\nNEW BOOK ENTRY\n";
        cout << "Enter Book No: ";
        cin >> bno;
        cin.ignore();

        cout << "Enter Book Name: ";
        cin.getline(bname, 50);

        cout << "Enter Author Name: ";
        cin.getline(aname, 20);

        cout << "\nBook Created Successfully.\n";
    }

    void showBook() const {
        cout << "\nBook Number: " << bno;
        cout << "\nBook Name: " << bname;
        cout << "\nAuthor Name: " << aname << "\n";
    }

    void modifyBook() {
        cout << "\nBook Number: " << bno;
        cin.ignore();
        cout << "\nModify Book Name: ";
        cin.getline(bname, 50);
        cout << "Modify Author Name: ";
        cin.getline(aname, 20);
    }

    const char* retBno() const {
        return bno;
    }

    void report() const {
        cout << left << setw(15) << bno << setw(30) << bname << setw(30) << aname << "\n";
    }
};

class Student {
    char admno[6];
    char name[20];
    char stbno[6];
    int token;

public:
    void createStudent() {
        clearScreen();
        cout << "\nNEW STUDENT ENTRY\n";
        cout << "Enter Admission No: ";
        cin >> admno;
        cin.ignore();

        cout << "Enter Student Name: ";
        cin.getline(name, 20);

        token = 0;
        stbno[0] = '\0';
        cout << "\nStudent Record Created.\n";
    }

    void showStudent() const {
        cout << "\nAdmission Number: " << admno;
        cout << "\nStudent Name: " << name;
        cout << "\nBooks Issued: " << token;
        if (token == 1) {
            cout << "\nBook Number: " << stbno;
        }
        cout << "\n";
    }

    void modifyStudent() {
        cout << "\nAdmission No: " << admno;
        cin.ignore();
        cout << "\nModify Student Name: ";
        cin.getline(name, 20);
    }

    const char* retAdmno() const {
        return admno;
    }

    const char* retStbno() const {
        return stbno;
    }

    int retToken() const {
        return token;
    }

    void addToken() {
        token = 1;
    }

    void resetToken() {
        token = 0;
    }

    void getStbno(const char* t) {
        strncpy(stbno, t, 5);
        stbno[5] = '\0';
    }

    void report() const {
        cout << left << setw(20) << admno << setw(20) << name << setw(10) << token << "\n";
    }
};

void writeBook() {
    char ch;
    Book bk;
    fstream fp;
    fp.open("book.dat", ios::out | ios::app | ios::binary);
    do {
        clearScreen();
        bk.createBook();
        fp.write((char*)&bk, sizeof(Book));
        cout << "\nAdd another record? (y/n): ";
        cin >> ch;
    } while (ch == 'y' || ch == 'Y');
    fp.close();
}

void writeStudent() {
    char ch;
    Student st;
    fstream fp;
    fp.open("student.dat", ios::out | ios::app | ios::binary);
    do {
        clearScreen();
        st.createStudent();
        fp.write((char*)&st, sizeof(Student));
        cout << "\nAdd another record? (y/n): ";
        cin >> ch;
    } while (ch == 'y' || ch == 'Y');
    fp.close();
}

void displaySpb(const char* n) {
    cout << "\nBOOK DETAILS\n";
    int flag = 0;
    Book bk;
    fstream fp;
    fp.open("book.dat", ios::in | ios::binary);

    while (fp.read((char*)&bk, sizeof(Book))) {
        if (strcmp(bk.retBno(), n) == 0) {
            bk.showBook();
            flag = 1;
        }
    }
    fp.close();
    if (flag == 0) {
        cout << "\nBook does not exist.\n";
    }
    pauseScreen();
}

void displaySps(const char* n) {
    cout << "\nSTUDENT DETAILS\n";
    int flag = 0;
    Student st;
    fstream fp;
    fp.open("student.dat", ios::in | ios::binary);

    while (fp.read((char*)&st, sizeof(Student))) {
        if (strcmp(st.retAdmno(), n) == 0) {
            st.showStudent();
            flag = 1;
        }
    }
    fp.close();
    if (flag == 0) {
        cout << "\nStudent does not exist.\n";
    }
    pauseScreen();
}

void modifyBook() {
    char n[6];
    int found = 0;
    Book bk;
    clearScreen();
    cout << "\nMODIFY BOOK RECORD\n";
    cout << "Enter Book No: ";
    cin >> n;

    fstream fp;
    fp.open("book.dat", ios::in | ios::out | ios::binary);

    while (fp.read((char*)&bk, sizeof(Book)) && found == 0) {
        if (strcmp(bk.retBno(), n) == 0) {
            bk.showBook();
            cout << "\nEnter new book details:\n";
            bk.modifyBook();
            int pos = -1 * static_cast<int>(sizeof(bk));
            fp.seekp(pos, ios::cur);
            fp.write((char*)&bk, sizeof(Book));
            cout << "\nRecord Updated.\n";
            found = 1;
        }
    }
    fp.close();
    if (found == 0) {
        cout << "\nRecord Not Found.\n";
    }
    pauseScreen();
}

void modifyStudent() {
    char n[6];
    int found = 0;
    Student st;
    clearScreen();
    cout << "\nMODIFY STUDENT RECORD\n";
    cout << "Enter Admission No: ";
    cin >> n;

    fstream fp;
    fp.open("student.dat", ios::in | ios::out | ios::binary);

    while (fp.read((char*)&st, sizeof(Student)) && found == 0) {
        if (strcmp(st.retAdmno(), n) == 0) {
            st.showStudent();
            cout << "\nEnter new student details:\n";
            st.modifyStudent();
            int pos = -1 * static_cast<int>(sizeof(st));
            fp.seekp(pos, ios::cur);
            fp.write((char*)&st, sizeof(Student));
            cout << "\nRecord Updated.\n";
            found = 1;
        }
    }
    fp.close();
    if (found == 0) {
        cout << "\nRecord Not Found.\n";
    }
    pauseScreen();
}

void deleteStudent() {
    char n[6];
    int flag = 0;
    Student st;
    clearScreen();
    cout << "\nDELETE STUDENT RECORD\n";
    cout << "Enter Admission No: ";
    cin >> n;

    fstream fp;
    fp.open("student.dat", ios::in | ios::binary);
    fstream fp2;
    fp2.open("temp.dat", ios::out | ios::binary);

    fp.seekg(0, ios::beg);
    while (fp.read((char*)&st, sizeof(Student))) {
        if (strcmp(st.retAdmno(), n) != 0) {
            fp2.write((char*)&st, sizeof(Student));
        } else {
            flag = 1;
        }
    }
    fp2.close();
    fp.close();

    remove("student.dat");
    rename("temp.dat", "student.dat");

    if (flag == 1) {
        cout << "\nRecord Deleted.\n";
    } else {
        cout << "\nRecord Not Found.\n";
    }
    pauseScreen();
}

void deleteBook() {
    char n[6];
    int flag = 0;
    Book bk;
    clearScreen();
    cout << "\nDELETE BOOK RECORD\n";
    cout << "Enter Book No: ";
    cin >> n;

    fstream fp;
    fp.open("book.dat", ios::in | ios::binary);
    fstream fp2;
    fp2.open("Temp.dat", ios::out | ios::binary);

    fp.seekg(0, ios::beg);
    while (fp.read((char*)&bk, sizeof(Book))) {
        if (strcmp(bk.retBno(), n) != 0) {
            fp2.write((char*)&bk, sizeof(Book));
        } else {
            flag = 1;
        }
    }
    fp2.close();
    fp.close();

    remove("book.dat");
    rename("Temp.dat", "book.dat");

    if (flag == 1) {
        cout << "\nRecord Deleted.\n";
    } else {
        cout << "\nRecord Not Found.\n";
    }
    pauseScreen();
}

void displayAllStudents() {
    clearScreen();
    Student st;
    fstream fp;
    fp.open("student.dat", ios::in | ios::binary);
    if (!fp) {
        cout << "File could not be opened.\n";
        pauseScreen();
        return;
    }

    cout << "\n\n\t\tSTUDENT LIST\n\n";
    cout << "==================================================================\n";
    cout << left << setw(20) << "Admission No" << setw(20) << "Name" << setw(10) << "Book Issued\n";
    cout << "==================================================================\n";

    while (fp.read((char*)&st, sizeof(Student))) {
        st.report();
    }
    fp.close();
    pauseScreen();
}

void displayAllBooks() {
    clearScreen();
    Book bk;
    fstream fp;
    fp.open("book.dat", ios::in | ios::binary);
    if (!fp) {
        cout << "File could not be opened.\n";
        pauseScreen();
        return;
    }

    cout << "\n\n\t\tBOOK LIST\n\n";
    cout << "================================================================================\n";
    cout << left << setw(15) << "Book No" << setw(30) << "Book Name" << setw(30) << "Author\n";
    cout << "================================================================================\n";

    while (fp.read((char*)&bk, sizeof(Book))) {
        bk.report();
    }
    fp.close();
    pauseScreen();
}

void bookIssue() {
    char sn[6], bn[6];
    int found = 0, flag = 0;
    Student st;
    Book bk;

    clearScreen();
    cout << "\nBOOK ISSUE\n";
    cout << "Enter Admission No: ";
    cin >> sn;

    fstream fp;
    fstream fp1;
    fp.open("student.dat", ios::in | ios::out | ios::binary);
    fp1.open("book.dat", ios::in | ios::out | ios::binary);

    while (fp.read((char*)&st, sizeof(Student)) && found == 0) {
        if (strcmp(st.retAdmno(), sn) == 0) {
            found = 1;
            if (st.retToken() == 0) {
                cout << "Enter Book No: ";
                cin >> bn;
                while (fp1.read((char*)&bk, sizeof(Book)) && flag == 0) {
                    if (strcmp(bk.retBno(), bn) == 0) {
                        flag = 1;
                        st.addToken();
                        st.getStbno(bk.retBno());
                        int pos = -1 * static_cast<int>(sizeof(st));
                        fp.seekp(pos, ios::cur);
                        fp.write((char*)&st, sizeof(Student));
                        cout << "\nBook Issued Successfully.\n";
                    }
                }
                if (flag == 0) {
                    cout << "\nBook No. Does Not Exist.\n";
                }
            } else {
                cout << "\nStudent has not returned the previous book.\n";
            }
        }
    }
    if (found == 0) {
        cout << "\nStudent Record Does Not Exist.\n";
    }

    fp.close();
    fp1.close();
    pauseScreen();
}

void bookDeposit() {
    char sn[6];
    int found = 0, flag = 0, day, fine;
    Student st;
    Book bk;

    clearScreen();
    cout << "\nBOOK DEPOSIT\n";
    cout << "Enter Admission No: ";
    cin >> sn;

    fstream fp;
    fstream fp1;
    fp.open("student.dat", ios::in | ios::out | ios::binary);
    fp1.open("book.dat", ios::in | ios::binary);

    while (fp.read((char*)&st, sizeof(Student)) && found == 0) {
        if (strcmp(st.retAdmno(), sn) == 0) {
            found = 1;
            if (st.retToken() == 1) {
                while (fp1.read((char*)&bk, sizeof(Book)) && flag == 0) {
                    if (strcmp(bk.retBno(), st.retStbno()) == 0) {
                        flag = 1;
                        bk.showBook();
                        cout << "\nDays since issue: ";
                        cin >> day;
                        if (day > 15) {
                            fine = (day - 15) * 1;
                            cout << "Fine Applicable: " << fine << " Rs\n";
                        }
                        st.resetToken();
                        int pos = -1 * static_cast<int>(sizeof(st));
                        fp.seekp(pos, ios::cur);
                        fp.write((char*)&st, sizeof(Student));
                        cout << "\nBook Deposited Successfully.\n";
                    }
                }
                if (flag == 0) {
                    cout << "\nSystem Error: Book Does Not Exist.\n";
                }
            } else {
                cout << "\nNo books currently issued to this student.\n";
            }
        }
    }
    if (found == 0) {
        cout << "\nStudent Record Does Not Exist.\n";
    }

    fp.close();
    fp1.close();
    pauseScreen();
}

void start() {
    clearScreen();
    cout << "\n\n\tLIBRARY MANAGEMENT SYSTEM\n\n";
    pauseScreen();
}

void adminMenu() {
    int choice;
    do {
        clearScreen();
        cout << "\n\tADMINISTRATOR MENU\n";
        cout << "\n\t1. CREATE STUDENT RECORD";
        cout << "\n\t2. DISPLAY ALL STUDENT RECORDS";
        cout << "\n\t3. DISPLAY SPECIFIC STUDENT RECORD";
        cout << "\n\t4. MODIFY STUDENT RECORD";
        cout << "\n\t5. DELETE STUDENT RECORD";
        cout << "\n\t6. CREATE BOOK";
        cout << "\n\t7. DISPLAY ALL BOOKS";
        cout << "\n\t8. DISPLAY SPECIFIC BOOK";
        cout << "\n\t9. MODIFY BOOK RECORD";
        cout << "\n\t10. DELETE BOOK RECORD";
        cout << "\n\t11. RETURN TO MAIN MENU";
        cout << "\n\n\tENTER SELECTION (1-11): ";
        cin >> choice;

        switch (choice) {
            case 1: writeStudent(); break;
            case 2: displayAllStudents(); break;
            case 3: {
                char num[6];
                clearScreen();
                cout << "\nEnter Admission No: ";
                cin >> num;
                displaySps(num);
                break;
            }
            case 4: modifyStudent(); break;
            case 5: deleteStudent(); break;
            case 6: writeBook(); break;
            case 7: displayAllBooks(); break;
            case 8: {
                char num[6];
                clearScreen();
                cout << "\nEnter Book No: ";
                cin >> num;
                displaySpb(num);
                break;
            }
            case 9: modifyBook(); break;
            case 10: deleteBook(); break;
            case 11: return;
            default:
                cout << "\nInvalid Selection.\n";
                pauseScreen();
        }
    } while (choice != 11);
}

int main() {
    char choice;
    start();
    do {
        clearScreen();
        cout << "\n\tMAIN MENU\n";
        cout << "\n\t1. ISSUE BOOK";
        cout << "\n\t2. DEPOSIT BOOK";
        cout << "\n\t3. ADMINISTRATOR MENU";
        cout << "\n\t4. EXIT SYSTEM";
        cout << "\n\n\tENTER SELECTION (1-4): ";
        cin >> choice;

        switch (choice) {
            case '1': bookIssue(); break;
            case '2': bookDeposit(); break;
            case '3': adminMenu(); break;
            case '4': exit(0); break;
            default:
                cout << "\nInvalid Selection.\n";
                pauseScreen();
        }
    } while (choice != '4');

    return 0;
}
