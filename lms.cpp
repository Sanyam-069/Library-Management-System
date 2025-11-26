#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <limits>
using namespace std;

class Book {
public:
    int id;
    string title;
    string author;
    int quantity;

    void input() {
        cout << "Enter Book ID: ";
        while (!(cin >> id)) {
            cout << "Invalid ID. Enter numeric ID: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter Book Title: ";
        getline(cin, title);
        cout << "Enter Book Author: ";
        getline(cin, author);
        cout << "Enter Quantity: ";
        while (!(cin >> quantity)) {
            cout << "Invalid quantity. Enter numeric quantity: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    void display() const {
        cout << "ID: " << id
             << " | Title: " << title
             << " | Author: " << author
             << " | Qty: " << quantity << '\n';
    }

    string toRecord() const {
        stringstream ss;
        ss << id << '|' << title << '|' << author << '|' << quantity;
        return ss.str();
    }

    static bool fromRecord(const string& rec, Book& out) {
        if (rec.empty()) return false;
        stringstream ss(rec);
        string field;
        try {
            if (!getline(ss, field, '|')) return false;
            out.id = stoi(field);
            if (!getline(ss, out.title, '|')) return false;
            if (!getline(ss, out.author, '|')) return false;
            if (!getline(ss, field)) return false;
            out.quantity = stoi(field);
        } catch (...) {
            return false;
        }
        return true;
    }
};

void addBook() {
    Book b;
    cout << "\n--- Add Book ---\n";
    b.input();
    ofstream fout("library.dat", ios::app);
    if (!fout) {
        cout << "Error: cannot open data file for writing.\n";
        return;
    }
    fout << b.toRecord() << '\n';
    fout.close();
    cout << "Book added successfully.\n";
}

void displayBooks() {
    ifstream fin("library.dat");
    if (!fin) {
        cout << "No records found.\n";
        return;
    }
    cout << "\n--- Book Records ---\n";
    string line;
    while (getline(fin, line)) {
        Book b;
        if (Book::fromRecord(line, b)) b.display();
    }
    fin.close();
}

void searchBook() {
    cout << "\n--- Search Book ---\n";
    cout << "Enter Book ID: ";
    int searchID;
    while (!(cin >> searchID)) {
        cout << "Invalid input. Enter numeric ID: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    ifstream fin("library.dat");
    if (!fin) {
        cout << "No records found.\n";
        return;
    }

    string line;
    bool found = false;
    while (getline(fin, line)) {
        Book b;
        if (Book::fromRecord(line, b) && b.id == searchID) {
            cout << "Book Found:\n";
            b.display();
            found = true;
            break;
        }
    }
    fin.close();
    if (!found) cout << "Book with ID " << searchID << " not found.\n";
}

void modifyBook() {
    cout << "\n--- Modify Book ---\n";
    cout << "Enter Book ID to modify: ";
    int modId;
    while (!(cin >> modId)) {
        cout << "Invalid ID. Enter numeric ID: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    ifstream fin("library.dat");
    ofstream fout("temp.dat");
    if (!fin) {
        cout << "No records found.\n";
        return;
    }
    if (!fout) {
        cout << "Error: cannot create temp file.\n";
        fin.close();
        return;
    }

    string line;
    bool found = false;
    while (getline(fin, line)) {
        Book b;
        if (Book::fromRecord(line, b)) {
            if (b.id == modId) {
                cout << "Enter new details:\n";
                b.input();
                fout << b.toRecord() << '\n';
                found = true;
            } else {
                fout << line << '\n';
            }
        }
    }

    fin.close();
    fout.close();

    remove("library.dat");
    rename("temp.dat", "library.dat");

    if (found) cout << "Book modified successfully.\n";
    else cout << "Book ID " << modId << " not found.\n";
}

void deleteBook() {
    cout << "\n--- Delete Book ---\n";
    cout << "Enter Book ID to delete: ";
    int delId;
    while (!(cin >> delId)) {
        cout << "Invalid ID: Enter numeric ID: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    ifstream fin("library.dat");
    ofstream fout("temp.dat");
    if (!fin) {
        cout << "No records found.\n";
        return;
    }
    if (!fout) {
        cout << "Error: cannot create temporary file.\n";
        fin.close();
        return;
    }

    string line;
    bool found = false;
    while (getline(fin, line)) {
        Book b;
        if (Book::fromRecord(line, b)) {
            if (b.id == delId) {
                found = true;
            } else {
                fout << line << '\n';
            }
        }
    }

    fin.close();
    fout.close();

    remove("library.dat");
    rename("temp.dat", "library.dat");

    if (found) cout << "Book deleted successfully.\n";
    else cout << "Book ID " << delId << " not found.\n";


int main() {
    cout << "=== Simple Library Management System ===\n";
    while (true) {
        cout << "\nMenu:\n";
        cout << "1. Add Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Search Book by ID\n";
        cout << "4. Modify Book\n";
        cout << "5. Delete Book\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";

        int choice;
        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter number 1–6.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: searchBook(); break;
            case 4: modifyBook(); break;
            case 5: deleteBook(); break;
            case 6: cout << "Exiting... Goodbye.\n"; return 0;
            default: cout << "Invalid choice. Try again.\n";
        }
    }
}
