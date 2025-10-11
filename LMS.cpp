#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <chrono>
#include <cstdlib>

using namespace std;

// 🎨 Color Codes
#define GREEN   "\033[1;32m"
#define YELLOW  "\033[1;33m"
#define CYAN    "\033[1;36m"
#define RED     "\033[1;31m"
#define RESET   "\033[0m"

// 📚 Book Class
class Book {
public:
    int id;
    string title;
    string author;
    bool isAvailable;

    Book(int id, string title, string author)
        : id(id), title(title), author(author), isAvailable(true) {}
};

// 👤 Member Class
class Member {
public:
    int id;
    string name;
    vector<int> borrowedBooks;

    Member(int id, string name) : id(id), name(name) {}
};

// ⚙️ Library Class
class Library {
private:
    vector<Book> books;
    vector<Member> members;

public:
    void addBook(int id, string title, string author) {
        books.push_back(Book(id, title, author));
        cout << GREEN << "Book added successfully!" << RESET << endl;
    }

    void viewBooks() {
        cout << CYAN << "\n--- Library Books ---\n" << RESET;
        for (auto &book : books) {
            cout << book.id << ". " << book.title << " by " << book.author
                 << (book.isAvailable ? " (Available)" : " (Issued)") << endl;
        }
    }

    void addMember(int id, string name) {
        members.push_back(Member(id, name));
        cout << GREEN << "Member added successfully!" << RESET << endl;
    }

    void viewMembers() {
        cout << CYAN << "\n--- Library Members ---\n" << RESET;
        for (auto &m : members)
            cout << m.id << ". " << m.name << endl;
    }

    void issueBook(int bookId, int memberId) {
        for (auto &book : books) {
            if (book.id == bookId && book.isAvailable) {
                for (auto &member : members) {
                    if (member.id == memberId) {
                        member.borrowedBooks.push_back(bookId);
                        book.isAvailable = false;
                        cout << YELLOW << "Book issued to " << member.name << "!" << RESET << endl;
                        return;
                    }
                }
            }
        }
        cout << RED << "Book not available or member not found!" << RESET << endl;
    }

    void returnBook(int bookId, int memberId) {
        for (auto &member : members) {
            if (member.id == memberId) {
                for (auto &book : books) {
                    if (book.id == bookId && !book.isAvailable) {
                        book.isAvailable = true;
                        cout << GREEN << "Book returned successfully!" << RESET << endl;
                        return;
                    }
                }
            }
        }
        cout << RED << "Invalid book or member ID!" << RESET << endl;
    }
};

// ⏳ Utility Functions
void loadingAnimation() {
    cout << "Processing";
    for (int i = 0; i < 3; i++) {
        cout << ".";
        this_thread::sleep_for(chrono::milliseconds(400));
    }
    cout << endl;
}

void pressEnter() {
    cout << "\nPress Enter to continue...";
    cin.ignore();
    cin.get();
}

// 🧭 Main Menu
int main() {
    Library library;
    int choice;

    while (true) {
        system("cls"); // Clear screen (use "clear" for Linux)
        cout << CYAN << "\n====== Library Management System ======\n" << RESET;
        cout << "1. Add Book\n";
        cout << "2. View Books\n";
        cout << "3. Add Member\n";
        cout << "4. View Members\n";
        cout << "5. Issue Book\n";
        cout << "6. Return Book\n";
        cout << "7. Exit\n";
        cout << YELLOW << "Enter your choice: " << RESET;
        cin >> choice;

        system("cls");
        switch (choice) {
            case 1: {
                int id;
                string title, author;
                cout << "Enter Book ID: ";
                cin >> id;
                cin.ignore();
                cout << "Enter Book Title: ";
                getline(cin, title);
                cout << "Enter Author: ";
                getline(cin, author);
                loadingAnimation();
                library.addBook(id, title, author);
                pressEnter();
                break;
            }
            case 2:
                loadingAnimation();
                library.viewBooks();
                pressEnter();
                break;
            case 3: {
                int id;
                string name;
                cout << "Enter Member ID: ";
                cin >> id;
                cin.ignore();
                cout << "Enter Member Name: ";
                getline(cin, name);
                loadingAnimation();
                library.addMember(id, name);
                pressEnter();
                break;
            }
            case 4:
                loadingAnimation();
                library.viewMembers();
                pressEnter();
                break;
            case 5: {
                int bookId, memberId;
                cout << "Enter Book ID: ";
                cin >> bookId;
                cout << "Enter Member ID: ";
                cin >> memberId;
                loadingAnimation();
                library.issueBook(bookId, memberId);
                pressEnter();
                break;
            }
            case 6: {
                int bookId, memberId;
                cout << "Enter Book ID: ";
                cin >> bookId;
                cout << "Enter Member ID: ";
                cin >> memberId;
                loadingAnimation();
                library.returnBook(bookId, memberId);
                pressEnter();
                break;
            }
            case 7:
                cout << GREEN << "Thank you for using the Library System!" << RESET << endl;
                return 0;
            default:
                cout << RED << "Invalid choice! Try again." << RESET << endl;
                pressEnter();
        }
    }
}
