#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>

using namespace std;

// Structure to hold book details
struct Book {
    int id;
    string title;
    string author;
    bool isAvailable;
};

class Library {
private:
    vector<Book> books;
    vector<int> borrowedBookIds; // Tracks the IDs of books the current user has borrowed

    // Helper function to find a book index by ID
    int findBookById(int id) {
        for (size_t i = 0; i < books.size(); i++) {
            if (books[i].id == id) {
                return i;
            }
        }
        return -1;
    }

    // Helper function to find a book index by Title
    int findBookByTitle(const string& title) {
        for (size_t i = 0; i < books.size(); i++) {
            // Case-insensitive comparison could be added here, 
            // but exact match is used for simplicity.
            if (books[i].title == title) {
                return i;
            }
        }
        return -1;
    }

public:
    // Constructor with some default books
    Library() {
        books.push_back({ 101, "1984", "George Orwell", true });
        books.push_back({ 102, "To Kill a Mockingbird", "Harper Lee", true });
        books.push_back({ 103, "The Great Gatsby", "F. Scott Fitzgerald", true });
        books.push_back({ 104, "Moby Dick", "Herman Melville", true });
    }

    // 1. View Available Books
    void viewAvailableBooks() {
        cout << "\n--- Available Books ---\n";
        bool found = false;
        for (const auto& book : books) {
            if (book.isAvailable) {
                cout << "ID: " << book.id
                    << " | Title: " << book.title
                    << " | Author: " << book.author << "\n";
                found = true;
            }
        }
        if (!found) {
            cout << "No books are currently available.\n";
        }
        cout << "-----------------------\n";
    }

    // 2. Borrow a Book
    void borrowBook() {
        cout << "\n--- Borrow a Book ---\n";
        cout << "Borrow by (1) ID or (2) Title? Enter choice: ";
        int choice;
        cin >> choice;

        // Clear input buffer
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        int index = -1;

        if (choice == 1) {
            int id;
            cout << "Enter Book ID: ";
            cin >> id;
            index = findBookById(id);
        }
        else if (choice == 2) {
            string title;
            cout << "Enter Book Title: ";
            getline(cin, title);
            index = findBookByTitle(title);
        }
        else {
            cout << "Invalid choice.\n";
            return;
        }

        if (index != -1) {
            if (books[index].isAvailable) {
                books[index].isAvailable = false;
                borrowedBookIds.push_back(books[index].id);
                cout << "Success! You have borrowed \"" << books[index].title << "\".\n";
            }
            else {
                cout << "Sorry, that book is currently borrowed by someone else.\n";
            }
        }
        else {
            cout << "Book not found in the library.\n";
        }
    }

    // 3. Return a Book
    void returnBook() {
        cout << "\n--- Return a Book ---\n";
        if (borrowedBookIds.empty()) {
            cout << "You haven't borrowed any books.\n";
            return;
        }

        int id;
        cout << "Enter the ID of the book you want to return: ";
        cin >> id;

        // Check if the user actually borrowed this book
        auto it = find(borrowedBookIds.begin(), borrowedBookIds.end(), id);
        if (it != borrowedBookIds.end()) {
            int index = findBookById(id);
            if (index != -1) {
                books[index].isAvailable = true;
                borrowedBookIds.erase(it);
                cout << "Success! You have returned \"" << books[index].title << "\".\n";
            }
        }
        else {
            cout << "You don't have a book with this ID in your borrowed list.\n";
        }
    }

    // 4. View My Borrowed Books
    void viewMyBorrowedBooks() {
        cout << "\n--- My Borrowed Books ---\n";
        if (borrowedBookIds.empty()) {
            cout << "You haven't borrowed any books.\n";
            cout << "-------------------------\n";
            return;
        }

        for (int id : borrowedBookIds) {
            int index = findBookById(id);
            if (index != -1) {
                cout << "ID: " << books[index].id
                    << " | Title: " << books[index].title
                    << " | Author: " << books[index].author << "\n";
            }
        }
        cout << "-------------------------\n";
    }

    // 5. Add a Book to Library
    void addBook() {
        cout << "\n--- Add a New Book ---\n";
        Book newBook;

        cout << "Enter Book ID (integer): ";
        cin >> newBook.id;

        // Clear input buffer before reading strings
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        // Check if ID already exists
        if (findBookById(newBook.id) != -1) {
            cout << "A book with this ID already exists! Addition failed.\n";
            return;
        }

        cout << "Enter Book Title: ";
        getline(cin, newBook.title);

        cout << "Enter Book Author: ";
        getline(cin, newBook.author);

        newBook.isAvailable = true;
        books.push_back(newBook);

        cout << "Success! Book added to the library.\n";
    }
};

int main() {
    Library myLibrary;
    int choice;

    cout << "Welcome to the Library Management System!\n";

    do {
        cout << "\n===============================\n";
        cout << "            MENU\n";
        cout << "===============================\n";
        cout << "1. View Available Books\n";
        cout << "2. Borrow a Book\n";
        cout << "3. Return a Book\n";
        cout << "4. View My Borrowed Books\n";
        cout << "5. Add a Book to Library\n";
        cout << "6. Exit\n";
        cout << "===============================\n";
        cout << "Enter your choice (1-6): ";

        // Handle non-integer inputs gracefully
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = 0; // Trigger default switch case
        }

        switch (choice) {
        case 1:
            myLibrary.viewAvailableBooks();
            break;
        case 2:
            myLibrary.borrowBook();
            break;
        case 3:
            myLibrary.returnBook();
            break;
        case 4:
            myLibrary.viewMyBorrowedBooks();
            break;
        case 5:
            myLibrary.addBook();
            break;
        case 6:
            cout << "\nThank you for using the Library Management System. Goodbye!\n";
            break;
        default:
            cout << "\nInvalid choice. Please enter a number between 1 and 6.\n";
        }
    } while (choice != 6);

    return 0;
}