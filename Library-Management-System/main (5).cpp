#include <iostream>
#include <string>
#include <limits>
#include <stdexcept>
#include <cctype>
using namespace std;



const int MAX_ITEMS = 100;

// Abstract base class

class LibraryItem {
private:
    string title;
    string author;
    string dueDate;

protected:
    bool isCheckedOut;

public:
    LibraryItem(const string& t, const string& a)
        : dueDate("Not Assigned"), isCheckedOut(false) {
        setTitle(t);
        setAuthor(a);
    }

    virtual ~LibraryItem() = default;

    // Getters
    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    string getDueDate() const { return dueDate; }

    // Setters
    void setTitle(const string& newTitle) {
        if (newTitle.empty()) {
            throw invalid_argument("Title cannot be empty!");
        }
        title = newTitle;
    }

    void setAuthor(const string& newAuthor) {
        if (newAuthor.empty()) {
            throw invalid_argument("Author cannot be empty!");
        }
        author = newAuthor;
    }

    void setDueDate(const string& newDueDate) {
        dueDate = newDueDate;
    }

    // Pure virtual functions
    virtual void checkOut() = 0;
    virtual void returnItem() = 0;
    virtual void displayDetails() const = 0;
};

// Basic ISBN format validation: accepts 10 or 13 digits.
// This checks the format, not the ISBN checksum.
bool validISBN(const string& isbn) {
    if (isbn.length() != 10 && isbn.length() != 13) {
        return false;
    }

    for (unsigned char ch : isbn) {
        if (!isdigit(ch)) {
            return false;
        }
    }
    return true;
}

// Derived class: Book
class Book : public LibraryItem {
private:
    string isbn;

public:
    Book(const string& t, const string& a, const string& i)
        : LibraryItem(t, a), isbn(i) {
        if (!validISBN(i)) {
            throw invalid_argument("Invalid ISBN! Enter 10 or 13 digits.");
        }
    }

    void checkOut() override {
        if (isCheckedOut) {
            throw runtime_error("Book is already checked out!");
        }
        isCheckedOut = true;
        setDueDate("7 days from checkout");
        cout << "Book checked out successfully!\n";
    }

    void returnItem() override {
        if (!isCheckedOut) {
            throw runtime_error("Book is not checked out!");
        }
        isCheckedOut = false;
        setDueDate("Not Assigned");
        cout << "Book returned successfully!\n";
    }

    void displayDetails() const override {
        cout << "\nType: Book"
             << "\nTitle: " << getTitle()
             << "\nAuthor: " << getAuthor()
             << "\nISBN: " << isbn
             << "\nDue Date: " << getDueDate()
             << "\nStatus: " << (isCheckedOut ? "Checked Out" : "Available")
             << "\n--------------------------\n";
    }
};

// Derived class: DVD
class DVD : public LibraryItem {
private:
    int duration;

public:
    DVD(const string& t, const string& a, int d)
        : LibraryItem(t, a), duration(d) {
        if (d <= 0) {
            throw invalid_argument("Duration must be positive!");
        }
    }

    void checkOut() override {
        if (isCheckedOut) {
            throw runtime_error("DVD is already checked out!");
        }
        isCheckedOut = true;
        setDueDate("3 days from checkout");
        cout << "DVD checked out successfully!\n";
    }

    void returnItem() override {
        if (!isCheckedOut) {
            throw runtime_error("DVD is not checked out!");
        }
        isCheckedOut = false;
        setDueDate("Not Assigned");
        cout << "DVD returned successfully!\n";
    }

    void displayDetails() const override {
        cout << "\nType: DVD"
             << "\nTitle: " << getTitle()
             << "\nAuthor: " << getAuthor()
             << "\nDuration: " << duration << " minutes"
             << "\nDue Date: " << getDueDate()
             << "\nStatus: " << (isCheckedOut ? "Checked Out" : "Available")
             << "\n--------------------------\n";
    }
};

// Derived class: Magazine
class Magazine : public LibraryItem {
private:
    int issueNumber;

public:
    Magazine(const string& t, const string& a, int issue)
        : LibraryItem(t, a), issueNumber(issue) {
        if (issue <= 0) {
            throw invalid_argument("Issue number must be positive!");
        }
    }

    void checkOut() override {
        if (isCheckedOut) {
            throw runtime_error("Magazine is already checked out!");
        }
        isCheckedOut = true;
        setDueDate("2 days from checkout");
        cout << "Magazine checked out successfully!\n";
    }

    void returnItem() override {
        if (!isCheckedOut) {
            throw runtime_error("Magazine is not checked out!");
        }
        isCheckedOut = false;
        setDueDate("Not Assigned");
        cout << "Magazine returned successfully!\n";
    }

    void displayDetails() const override {
        cout << "\nType: Magazine"
             << "\nTitle: " << getTitle()
             << "\nAuthor: " << getAuthor()
             << "\nIssue Number: " << issueNumber
             << "\nDue Date: " << getDueDate()
             << "\nStatus: " << (isCheckedOut ? "Checked Out" : "Available")
             << "\n--------------------------\n";
    }
};

// Library catalog manages dynamically allocated LibraryItem objects.
class Library {
private:
    LibraryItem* libraryItems[MAX_ITEMS]{};
    int count = 0;

public:
    Library() = default;

    // Prevent accidental copying of a class that owns raw pointers.
    Library(const Library&) = delete;
    Library& operator=(const Library&) = delete;

    ~Library() {
        for (int i = 0; i < count; ++i) {
            delete libraryItems[i];
        }
    }

    void addItem(LibraryItem* item) {
        if (item == nullptr) {
            throw invalid_argument("Cannot add an empty item!");
        }
        if (count >= MAX_ITEMS) {
            delete item;
            throw runtime_error("Library catalog is full!");
        }
        libraryItems[count++] = item;
        cout << "Item added successfully!\n";
    }

    void displayAll() const {
        if (count == 0) {
            cout << "\nNo items available in library.\n";
            return;
        }
        cout << "\n===== ALL LIBRARY ITEMS =====\n";
        for (int i = 0; i < count; ++i) {
            libraryItems[i]->displayDetails();
        }
    }

    int searchItem(const string& title) const {
        for (int i = 0; i < count; ++i) {
            if (libraryItems[i]->getTitle() == title) {
                return i;
            }
        }
        return -1;
    }

    void search() const {
        string title;
        cout << "Enter item title: ";
        getline(cin, title);

        int index = searchItem(title);
        if (index != -1) {
            cout << "\nItem found!\n";
            libraryItems[index]->displayDetails();
        } else {
            cout << "\nItem not found!\n";
        }
    }

    void checkout() {
        string title;
        cout << "Enter title to checkout: ";
        getline(cin, title);

        int index = searchItem(title);
        if (index == -1) {
            throw runtime_error("Item not found!");
        }
        libraryItems[index]->checkOut();
    }

    void returnItem() {
        string title;
        cout << "Enter title to return: ";
        getline(cin, title);

        int index = searchItem(title);
        if (index == -1) {
            throw runtime_error("Item not found!");
        }
        libraryItems[index]->returnItem();
    }

    void removeItem() {
        string title;
        cout << "Enter title to remove: ";
        getline(cin, title);

        int index = searchItem(title);
        if (index == -1) {
            throw runtime_error("Item not found!");
        }

        delete libraryItems[index];
        for (int i = index; i < count - 1; ++i) {
            libraryItems[i] = libraryItems[i + 1];
        }
        libraryItems[--count] = nullptr;
        cout << "Item removed successfully!\n";
    }
};

// Read an integer safely and discard any extra input on the line.
int getNumber(const string& message) {
    int number;
    while (true) {
        cout << message;
        if (cin >> number) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return number;
        }

        cout << "Invalid input! Enter a whole number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int main() {
    Library library;
    int choice;

    cout << "====================================\n";
    cout << "      LIBRARY MANAGEMENT SYSTEM\n";
    cout << "====================================\n";

    do {
        cout << "\n========== MAIN MENU ==========\n";
        cout << "1. Add Book\n";
        cout << "2. Add DVD\n";
        cout << "3. Add Magazine\n";
        cout << "4. Display All Items\n";
        cout << "5. Search Item\n";
        cout << "6. Check Out Item\n";
        cout << "7. Return Item\n";
        cout << "8. Remove Item\n";
        cout << "9. Exit\n";
        cout << "===============================\n";

        choice = getNumber("Enter your choice: ");

        try {
            string title, author;

            switch (choice) {
                case 1: {
                    cout << "Enter Book Title: ";
                    getline(cin, title);
                    cout << "Enter Author Name: ";
                    getline(cin, author);

                    string isbn;
                    cout << "Enter ISBN (10 or 13 digits): ";
                    getline(cin, isbn);

                    library.addItem(new Book(title, author, isbn));
                    break;
                }

                case 2: {
                    cout << "Enter DVD Title: ";
                    getline(cin, title);
                    cout << "Enter Author/Director Name: ";
                    getline(cin, author);
                    int duration = getNumber("Enter Duration (minutes): ");

                    library.addItem(new DVD(title, author, duration));
                    break;
                }

                case 3: {
                    cout << "Enter Magazine Title: ";
                    getline(cin, title);
                    cout << "Enter Author/Publisher Name: ";
                    getline(cin, author);
                    int issue = getNumber("Enter Issue Number: ");

                    library.addItem(new Magazine(title, author, issue));
                    break;
                }

                case 4:
                    library.displayAll();
                    break;

                case 5:
                    library.search();
                    break;

                case 6:
                    library.checkout();
                    break;

                case 7:
                    library.returnItem();
                    break;

                case 8:
                    library.removeItem();
                    break;

                case 9:
                    cout << "\nThank you for using Library Management System!\n";
                    break;

                default:
                    cout << "\nInvalid choice! Please try again.\n";
            }
        } catch (const exception& e) {
            cout << "\nError: " << e.what() << '\n';
        } catch (...) {
            cout << "\nAn unknown error occurred!\n";
        }

    } while (choice != 9);

    return 0;
}
