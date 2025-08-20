#include <iostream>
#include <vector>
#include <string>
#include <ctime>
using namespace std;

struct Book {
    string title;
    string author;
    string isbn;
    bool available = true;
};

struct Borrower {
    string name;
    string id;
};

struct Transaction {
    string borrowerId;
    string isbn;
    time_t checkoutDate;
    bool returned = false;
};

vector<Book> books;
vector<Borrower> borrowers;
vector<Transaction> transactions;

void addBook(string title, string author, string isbn) {
    books.push_back({title, author, isbn, true});
}

void addBorrower(string name, string id) {
    borrowers.push_back({name, id});
}

void searchBook(string keyword) {
    cout << "\nSearch Results:\n";
    for (auto &book : books) {
        if (book.title.find(keyword) != string::npos ||
            book.author.find(keyword) != string::npos ||
            book.isbn.find(keyword) != string::npos) {
            cout << "Title: " << book.title
                 << ", Author: " << book.author
                 << ", ISBN: " << book.isbn
                 << ", Available: " << (book.available ? "Yes" : "No") << endl;
        }
    }
}

void checkoutBook(string borrowerId, string isbn) {
    for (auto &book : books) {
        if (book.isbn == isbn && book.available) {
            book.available = false;
            transactions.push_back({borrowerId, isbn, time(0), false});
            cout << "Book checked out successfully.\n";
            return;
        }
    }
    cout << "Book not available.\n";
}

void returnBook(string isbn) {
    for (auto &t : transactions) {
        if (t.isbn == isbn && !t.returned) {
            t.returned = true;
            for (auto &book : books) {
                if (book.isbn == isbn) {
                    book.available = true;
                }
            }
            time_t now = time(0);
            double days = difftime(now, t.checkoutDate) / (60 * 60 * 24);
            if (days > 14) {
                double fine = (days - 14) * 2;
                cout << "Book returned late. Fine: " << fine << endl;
            } else {
                cout << "Book returned on time.\n";
            }
            return;
        }
    }
    cout << "No active transaction found for this book.\n";
}

int main() {
    addBook("The C++ Programming Language", "Bjarne Stroustrup", "111");
    addBook("Effective Modern C++", "Scott Meyers", "222");
    addBorrower("Shikha", "B01");

    int choice;
    string input, borrowerId, isbn;

    do {
        cout << "\n===== Library Menu =====\n";
        cout << "1. Search Book\n";
        cout << "2. Checkout Book\n";
        cout << "3. Return Book\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter keyword (title/author/ISBN): ";
                cin.ignore();
                getline(cin, input);
                searchBook(input);
                break;
            case 2:
                cout << "Enter Borrower ID: ";
                cin >> borrowerId;
                cout << "Enter ISBN: ";
                cin >> isbn;
                checkoutBook(borrowerId, isbn);
                break;
            case 3:
                cout << "Enter ISBN to return: ";
                cin >> isbn;
                returnBook(isbn);
                break;
            case 4:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while (choice != 4);

    return 0;
}