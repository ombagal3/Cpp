# Library Management System (C++)

A menu-driven console application built in C++ to manage books, DVDs, and magazines. This project demonstrates core Object-Oriented Programming concepts.

## Features

- Add books, DVDs, and magazines
- Display all library items
- Search for an item by title
- Check out and return items
- Remove items from the catalog
- Validate ISBN format and positive numeric values
- Handle invalid input and runtime errors with exceptions
- Manage items using dynamic memory allocation

## OOP Concepts Demonstrated

| Concept | Implementation |
|---|---|
| Class and Object | `Library`, `Book`, `DVD`, and `Magazine` classes |
| Abstraction | Abstract `LibraryItem` base class |
| Encapsulation | Private data members with public getters and setters |
| Inheritance | `Book`, `DVD`, and `Magazine` inherit from `LibraryItem` |
| Polymorphism | Virtual functions called through `LibraryItem*` pointers |
| Dynamic Memory | Objects created using `new` and released using `delete` |
| Exception Handling | `try`, `throw`, `catch`, and standard exception classes |

## Project Structure

```text
Library-Management-System
├── main.cpp
└── README.md
```

## Requirements

- A C++ compiler such as GCC (g++)
- Visual Studio Code or another C++ IDE/editor

## Compile and Run

### Windows (PowerShell / Command Prompt)

```bash
g++ -std=c++11 main.cpp -o library
.\library.exe
```

### Linux / macOS

```bash
g++ -std=c++11 main.cpp -o library
./library
```

## Main Menu

1. Add Book
2. Add DVD
3. Add Magazine
4. Display All Items
5. Search Item
6. Check Out Item
7. Return Item
8. Remove Item
9. Exit

## Notes

- The catalog supports up to 100 items in one program run.
- Item data is stored in memory and is cleared when the application closes; file/database persistence is not implemented.
- ISBN validation checks that the value contains 10 or 13 digits. It does not verify the ISBN checksum.
- Due dates are represented by simple example labels (such as `7 days from checkout`), not calculated calendar dates.

## Output Screenshots

After running the program, capture screenshots of the actual console output and add them to a folder named `screenshots`.

Then add the following images to this README (update the filenames if needed):

### Main Menu

![Main Menu](screenshots/menu.png)

### Add and Display Items

![Add and Display Items](screenshots/add-and-display.png)

### Checkout and Return

![Checkout and Return](screenshots/checkout-return.png)

## Author

Add your name here.
