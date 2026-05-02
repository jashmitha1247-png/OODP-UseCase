#include <iostream>
#include <vector>
using namespace std;

// -------------------- BOOK CLASS --------------------
class Book {
private:
    int bookID;
    string title;
    string author;
    bool isIssued;

public:
    Book(int id, string t, string a) {
        bookID = id;
        title = t;
        author = a;
        isIssued = false;
    }

    int getID() { return bookID; }
    string getTitle() { return title; }

    bool getStatus() { return isIssued; }

    void issueBook() {
        isIssued = true;
    }

    void returnBook() {
        isIssued = false;
    }

    void display() {
        cout << "ID: " << bookID
             << " | Title: " << title
             << " | Author: " << author
             << " | Status: " << (isIssued ? "Issued" : "Available") << endl;
    }
};

// -------------------- USER CLASS --------------------
class User {
protected:
    int userID;
    string name;

public:
    User(int id, string n) {
        userID = id;
        name = n;
    }

    virtual void displayRole() {
        cout << "User: " << name << endl;
    }
};

// -------------------- STUDENT CLASS (INHERITANCE) --------------------
class Student : public User {
public:
    Student(int id, string n) : User(id, n) {}

    void displayRole() override {
        cout << "Student: " << name << endl;
    }
};

// -------------------- TEACHER CLASS (INHERITANCE) --------------------
class Teacher : public User {
public:
    Teacher(int id, string n) : User(id, n) {}

    void displayRole() override {
        cout << "Teacher: " << name << endl;
    }
};

// -------------------- LIBRARY CLASS --------------------
class Library {
private:
    vector<Book> books;

public:
    // Add Book
    void addBook() {
        int id;
        string title, author;

        cout << "Enter Book ID: ";
        cin >> id;
        cin.ignore();

        cout << "Enter Title: ";
        getline(cin, title);

        cout << "Enter Author: ";
        getline(cin, author);

        books.push_back(Book(id, title, author));
        cout << "Book Added Successfully!\n";
    }

    // Display Books
    void displayBooks() {
        if (books.empty()) {
            cout << "No books available.\n";
            return;
        }

        for (auto &b : books) {
            b.display();
        }
    }

    // Search Book
    void searchBook() {
        string title;
        cin.ignore();
        cout << "Enter title to search: ";
        getline(cin, title);

        for (auto &b : books) {
            if (b.getTitle() == title) {
                b.display();
                return;
            }
        }
        cout << "Book not found.\n";
    }

    // Issue Book
    void issueBook() {
        int id;
        cout << "Enter Book ID to issue: ";
        cin >> id;

        for (auto &b : books) {
            if (b.getID() == id) {
                if (!b.getStatus()) {
                    b.issueBook();
                    cout << "Book Issued!\n";
                } else {
                    cout << "Already Issued.\n";
                }
                return;
            }
        }
        cout << "Book not found.\n";
    }

    // Return Book
    void returnBook() {
        int id;
        cout << "Enter Book ID to return: ";
        cin >> id;

        for (auto &b : books) {
            if (b.getID() == id) {
                if (b.getStatus()) {
                    b.returnBook();
                    cout << "Book Returned!\n";
                } else {
                    cout << "Book was not issued.\n";
                }
                return;
            }
        }
        cout << "Book not found.\n";
    }
};

// -------------------- MAIN FUNCTION --------------------
int main() {
    Library lib;
    int choice;

    do {
        cout << "\n===== LIBRARY MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Book\n";
        cout << "2. Display Books\n";
        cout << "3. Search Book\n";
        cout << "4. Issue Book\n";
        cout << "5. Return Book\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            lib.addBook();
            break;
        case 2:
            lib.displayBooks();
            break;
        case 3:
            lib.searchBook();
            break;
        case 4:
            lib.issueBook();
            break;
        case 5:
            lib.returnBook();
            break;
        case 6:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 6);

    return 0;
}
