# Banking System (C++)

A beginner-friendly, menu-driven C++ console project demonstrating **inheritance, encapsulation, and runtime polymorphism**.

## Features

- Create Savings, Checking, and Fixed Deposit accounts.
- Display all accounts and search by account number.
- Deposit and withdraw money.
- Checking accounts support withdrawals within the configured overdraft limit.
- Calculate interest for Savings and Fixed Deposit accounts through a `BankAccount*` base-class pointer (runtime polymorphism).
- Private account data with getters and setters.
- A registry stores up to 100 different account objects using base-class pointers.
- Includes three sample accounts at startup so each account type can be tested immediately.

## Account classes

- `BankAccount`: Base class containing account number, account holder name, balance, transaction methods, and virtual functions.
- `SavingsAccount`: Derived class with an annual interest rate.
- `CheckingAccount`: Derived class with an overdraft limit and an overridden withdrawal function.
- `FixedDepositAccount`: Derived class with a deposit term in months and an annual interest rate.
- `BankingSystem`: Manages the account objects, searching, and display operations.

## Interest assumptions

This project uses simple interest for demonstration:

- Savings: `balance * annualRate / 100`
- Fixed Deposit: `balance * annualRate * termInMonths / 1200`
- Checking: no interest is calculated.

These are educational assumptions, not a model of a particular bank's product or interest policy.

## Sample accounts

| Account number | Holder | Type | Opening balance |
|---|---|---|---:|
| 1001 | Aarav Patel | Savings | Rs. 25,000.00 |
| 1002 | Diya Shah | Checking | Rs. 12,000.00 |
| 1003 | Rohan Mehta | Fixed Deposit | Rs. 50,000.00 |

## Requirements

- Windows with MSYS2/MinGW-w64, or another C++ compiler.
- C++11 or later.

## Compile and run in VS Code terminal (Windows PowerShell)

Open the folder containing `main.cpp` in VS Code, then run:

```powershell
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o banking_system.exe
.\banking_system.exe
```

If PowerShell says `g++ is not recognized`, install a compiler and add its `bin` directory to PATH. For MSYS2 UCRT64, the usual path is:

```text
C:\msys64\ucrt64\bin
```

Close and reopen VS Code after changing PATH.

## Menu

1. Create Savings Account
2. Create Checking Account
3. Create Fixed Deposit Account
4. Display All Accounts
5. Search Account by Number
6. Deposit Money
7. Withdraw Money
8. Calculate Interest
9. Exit

## Output screenshot

![Banking System output](screenshots/output.png)

See [`sample_output.txt`](sample_output.txt) for a sample console session.

## Project files

```text
BankingSystem/
├── main.cpp
├── README.md
├── sample_output.txt
└── screenshots/
    └── output.png
```

## Notes

This is an educational console project. It does not connect to a real bank, process real payments, or persist account records after the program closes. Review and understand the code before submitting it, and customize the sample data or explanations as appropriate for your assignment.
