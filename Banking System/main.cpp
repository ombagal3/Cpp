#include <iostream>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

// Base class: common information and operations for every bank account.
class BankAccount {
private:
    int accountNumber;
    string accountHolderName;
    double balance;



protected:
    // Derived classes can update the balance after applying their own rules.
    void updateBalance(double newBalance) {
        balance = newBalance;
    }

public:
    BankAccount() : accountNumber(0), accountHolderName(""), balance(0.0) {}

    BankAccount(int number, const string& holder, double openingBalance)
        : accountNumber(number), accountHolderName(holder), balance(openingBalance) {}

    virtual ~BankAccount() {}

    // Getters and setters keep the data members encapsulated.
    int getAccountNumber() const { return accountNumber; }
    string getAccountHolderName() const { return accountHolderName; }
    double getBalance() const { return balance; }

    void setAccountNumber(int number) {
        if (number > 0) accountNumber = number;
    }

    void setAccountHolderName(const string& holder) {
        accountHolderName = holder;
    }

    // The public setter does not allow a negative balance.
    // CheckingAccount uses the protected updateBalance() after checking its overdraft limit.
    void setBalance(double newBalance) {
        if (newBalance >= 0.0) balance = newBalance;
    }

    virtual bool deposit(double amount) {
        if (amount <= 0.0) return false;
        updateBalance(getBalance() + amount);
        return true;
    }

    virtual bool withdraw(double amount) {
        if (amount <= 0.0 || amount > getBalance()) return false;
        updateBalance(getBalance() - amount);
        return true;
    }

    // Virtual function enables runtime polymorphism through a BankAccount pointer.
    virtual double calculateInterest() const {
        return 0.0;
    }

    virtual void displayAccountInfo() const {
        cout << "Account Number : " << accountNumber << '\n';
        cout << "Account Holder : " << accountHolderName << '\n';
        cout << "Account Type   : General Bank Account\n";
        cout << "Balance        : Rs. " << fixed << setprecision(2) << balance << '\n';
    }
};

// SavingsAccount inherits the common data and behaviour from BankAccount.
class SavingsAccount : public BankAccount {
private:
    double interestRate; // Annual interest rate in percent.

public:
    SavingsAccount(int number, const string& holder, double openingBalance, double rate)
        : BankAccount(number, holder, openingBalance), interestRate(rate) {}

    double getInterestRate() const { return interestRate; }
    void setInterestRate(double rate) {
        if (rate >= 0.0) interestRate = rate;
    }

    double calculateInterest() const override {
        return getBalance() * interestRate / 100.0;
    }

    void displayAccountInfo() const override {
        cout << "Account Number : " << getAccountNumber() << '\n';
        cout << "Account Holder : " << getAccountHolderName() << '\n';
        cout << "Account Type   : Savings Account\n";
        cout << "Balance        : Rs. " << fixed << setprecision(2) << getBalance() << '\n';
        cout << "Interest Rate  : " << interestRate << "% per year\n";
    }
};

// CheckingAccount allows the balance to go below zero, within the overdraft limit.
class CheckingAccount : public BankAccount {
private:
    double overdraftLimit;

public:
    CheckingAccount(int number, const string& holder, double openingBalance, double limit)
        : BankAccount(number, holder, openingBalance), overdraftLimit(limit) {}

    double getOverdraftLimit() const { return overdraftLimit; }
    void setOverdraftLimit(double limit) {
        if (limit >= 0.0) overdraftLimit = limit;
    }

    bool checkOverdraft(double amount) const {
        return amount > 0.0 && amount <= getBalance() + overdraftLimit;
    }

    bool withdraw(double amount) override {
        if (!checkOverdraft(amount)) return false;
        updateBalance(getBalance() - amount);
        return true;
    }

    void displayAccountInfo() const override {
        cout << "Account Number : " << getAccountNumber() << '\n';
        cout << "Account Holder : " << getAccountHolderName() << '\n';
        cout << "Account Type   : Checking Account\n";
        cout << "Balance        : Rs. " << fixed << setprecision(2) << getBalance() << '\n';
        cout << "Overdraft Limit: Rs. " << overdraftLimit << '\n';
    }
};

// FixedDepositAccount calculates simple interest for the selected term in months.
class FixedDepositAccount : public BankAccount {
private:
    int term;             // Duration in months.
    double interestRate;  // Annual interest rate in percent.

public:
    FixedDepositAccount(int number, const string& holder, double openingBalance,
                        int months, double rate)
        : BankAccount(number, holder, openingBalance), term(months), interestRate(rate) {}

    int getTerm() const { return term; }
    double getInterestRate() const { return interestRate; }

    void setTerm(int months) {
        if (months > 0) term = months;
    }

    void setInterestRate(double rate) {
        if (rate >= 0.0) interestRate = rate;
    }

    double calculateInterest() const override {
        return getBalance() * interestRate * term / 1200.0;
    }

    void displayAccountInfo() const override {
        cout << "Account Number : " << getAccountNumber() << '\n';
        cout << "Account Holder : " << getAccountHolderName() << '\n';
        cout << "Account Type   : Fixed Deposit Account\n";
        cout << "Balance        : Rs. " << fixed << setprecision(2) << getBalance() << '\n';
        cout << "Deposit Term   : " << term << " months\n";
        cout << "Interest Rate  : " << interestRate << "% per year\n";
    }
};

// Stores different derived account types using base-class pointers.
class BankingSystem {
private:
    static const int MAX_ACCOUNTS = 100;
    BankAccount* accounts[MAX_ACCOUNTS];
    int totalAccounts;

public:
    BankingSystem() : totalAccounts(0) {
        for (int i = 0; i < MAX_ACCOUNTS; ++i) accounts[i] = nullptr;
    }

    ~BankingSystem() {
        for (int i = 0; i < totalAccounts; ++i) {
            delete accounts[i];
        }
    }

    bool addAccount(BankAccount* account) {
        if (account == nullptr || totalAccounts >= MAX_ACCOUNTS ||
            searchAccount(account->getAccountNumber()) != nullptr) {
            return false;
        }
        accounts[totalAccounts++] = account;
        return true;
    }

    BankAccount* searchAccount(int number) const {
        for (int i = 0; i < totalAccounts; ++i) {
            if (accounts[i]->getAccountNumber() == number) return accounts[i];
        }
        return nullptr;
    }

    void displayAllAccounts() const {
        if (totalAccounts == 0) {
            cout << "No accounts found.\n";
            return;
        }

        cout << "\n========== ALL BANK ACCOUNTS ==========\n";
        for (int i = 0; i < totalAccounts; ++i) {
            cout << "\nAccount " << (i + 1) << '\n';
            cout << "---------------------------------------\n";
            accounts[i]->displayAccountInfo();
            cout << "Estimated Interest: Rs. " << fixed << setprecision(2)
                 << accounts[i]->calculateInterest() << '\n';
        }
        cout << "---------------------------------------\n";
        cout << "Total Accounts: " << totalAccounts << '\n';
    }

    int getTotalAccounts() const { return totalAccounts; }
};

int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input. Please enter a whole number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double readDouble(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input. Please enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readText(const string& prompt) {
    string value;
    do {
        cout << prompt;
        getline(cin, value);
        if (value.empty()) cout << "This field cannot be empty. Please try again.\n";
    } while (value.empty());
    return value;
}

int readPositiveInt(const string& prompt) {
    int value;
    do {
        value = readInt(prompt);
        if (value <= 0) cout << "Please enter a value greater than zero.\n";
    } while (value <= 0);
    return value;
}

double readNonNegativeDouble(const string& prompt) {
    double value;
    do {
        value = readDouble(prompt);
        if (value < 0.0) cout << "Please enter zero or a positive amount.\n";
    } while (value < 0.0);
    return value;
}

void createAccount(BankingSystem& bank, int type) {
    int number = readPositiveInt("Enter Account Number: ");
    if (bank.searchAccount(number) != nullptr) {
        cout << "An account with this number already exists.\n";
        return;
    }

    string holder = readText("Enter Account Holder Name: ");
    double openingBalance = readNonNegativeDouble("Enter Opening Balance: Rs. ");
    BankAccount* newAccount = nullptr;

    if (type == 1) {
        double rate = readNonNegativeDouble("Enter Annual Interest Rate (%): ");
        newAccount = new SavingsAccount(number, holder, openingBalance, rate);
    } else if (type == 2) {
        double limit = readNonNegativeDouble("Enter Overdraft Limit: Rs. ");
        newAccount = new CheckingAccount(number, holder, openingBalance, limit);
    } else if (type == 3) {
        int months = readPositiveInt("Enter Fixed Deposit Term (months): ");
        double rate = readNonNegativeDouble("Enter Annual Interest Rate (%): ");
        newAccount = new FixedDepositAccount(number, holder, openingBalance, months, rate);
    }

    if (bank.addAccount(newAccount)) {
        cout << "Account created successfully!\n";
    } else {
        delete newAccount;
        cout << "Unable to create account. Account limit may have been reached.\n";
    }
}

void performTransaction(BankingSystem& bank, bool isDeposit) {
    int number = readPositiveInt("Enter Account Number: ");
    BankAccount* account = bank.searchAccount(number);
    if (account == nullptr) {
        cout << "Account not found!\n";
        return;
    }

    double amount = readNonNegativeDouble("Enter Amount: Rs. ");
    if (amount == 0.0) {
        cout << "Amount must be greater than zero.\n";
        return;
    }

    bool success = isDeposit ? account->deposit(amount) : account->withdraw(amount);
    if (success) {
        cout << (isDeposit ? "Deposit" : "Withdrawal") << " successful.\n";
        cout << "Updated Balance: Rs. " << fixed << setprecision(2)
             << account->getBalance() << '\n';
    } else {
        cout << (isDeposit ? "Deposit failed." : "Insufficient balance or overdraft limit exceeded.") << '\n';
    }
}

int main() {
    BankingSystem bank;
    int choice;

    // Sample accounts make all three account types available for the first demonstration.
    bank.addAccount(new SavingsAccount(1001, "Aarav Patel", 25000.00, 4.0));
    bank.addAccount(new CheckingAccount(1002, "Diya Shah", 12000.00, 5000.00));
    bank.addAccount(new FixedDepositAccount(1003, "Rohan Mehta", 50000.00, 12, 6.5));

    do {
        cout << "\n========== BANKING SYSTEM ==========\n";
        cout << "1. Create Savings Account\n";
        cout << "2. Create Checking Account\n";
        cout << "3. Create Fixed Deposit Account\n";
        cout << "4. Display All Accounts\n";
        cout << "5. Search Account by Number\n";
        cout << "6. Deposit Money\n";
        cout << "7. Withdraw Money\n";
        cout << "8. Calculate Interest\n";
        cout << "9. Exit\n";

        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1:
            case 2:
            case 3:
                createAccount(bank, choice);
                break;

            case 4:
                bank.displayAllAccounts();
                break;

            case 5: {
                int number = readPositiveInt("Enter Account Number to Search: ");
                BankAccount* account = bank.searchAccount(number);
                if (account != nullptr) {
                    cout << "\nAccount Found\n------------------------------\n";
                    account->displayAccountInfo();
                    cout << "Estimated Interest: Rs. " << fixed << setprecision(2)
                         << account->calculateInterest() << '\n';
                } else {
                    cout << "Account with number " << number << " not found!\n";
                }
                break;
            }

            case 6:
                performTransaction(bank, true);
                break;

            case 7:
                performTransaction(bank, false);
                break;

            case 8: {
                int number = readPositiveInt("Enter Account Number: ");
                BankAccount* account = bank.searchAccount(number);
                if (account != nullptr) {
                    cout << "Calculated Interest: Rs. " << fixed << setprecision(2)
                         << account->calculateInterest() << '\n';
                    cout << "(Checking accounts do not earn interest in this project.)\n";
                } else {
                    cout << "Account not found!\n";
                }
                break;
            }

            case 9:
                cout << "Thank you for using the Banking System. Goodbye!\n";
                break;

            default:
                cout << "Invalid choice. Please select 1 to 9.\n";
        }
    } while (choice != 9);

    return 0;
}
