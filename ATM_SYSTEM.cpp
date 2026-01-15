#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <ctime>  // For time functions

using namespace std;

/* ===================== 1. Bank (Parent) ===================== */
class Bank {
protected:
    string bankName;
public:
    Bank() { bankName = "ZAKA Bank"; }
    virtual ~Bank() {}
};

/* ===================== 2. Person (Composition) ===================== */
class Person {
protected:
    string name;
public:
    Person() { name = ""; }
    Person(string n) { name = n; }
    string getName() { return name; }
};

/* ===================== 3. Security (Composition) ===================== */
class Security {
private:
    int pin;
    int attempts;
    bool locked;
public:
    Security() { pin = 0; attempts = 0; locked = false; }
    Security(int p) { pin = p; attempts = 0; locked = false; }

    bool verifyPin(int inputPin) {
        if (locked) return false;
        if (inputPin == pin) {
            attempts = 0;
            return true;
        }
        attempts++;
        if (attempts >= 3) locked = true;
        return false;
    }

    bool isLocked() { return locked; }
    int getPin() { return pin; }
};

/* ===================== 4. Account (Child) ===================== */
class Account : public Bank {
private:
    int accountNo;
    double balance;
    Person customer;
    Security security;

public:
    Account() { accountNo = 0; balance = 0; }

    Account(int acc, string name, int pin, double bal)
        : customer(name), security(pin) {
        accountNo = acc;
        balance = bal;
    }

    int getAccountNo() { return accountNo; }
    double getBalance() { return balance; }
    string getName() { return customer.getName(); }

    bool login(int pin) { return security.verifyPin(pin); }
    bool locked() { return security.isLocked(); }

    void deposit(double amount) {
        if (amount <= 0) throw "Invalid deposit amount";
        balance += amount;
    }

    void withdraw(double amount) {
        if (amount > balance) throw "Insufficient balance";
        balance -= amount;
    }

    // Save format: ID/PIN/Balance/Name
    string toFile() {
        stringstream ss;
        ss << accountNo << "/" << security.getPin() << "/" << balance << "/" << customer.getName();
        return ss.str();
    }

    static Account fromFile(string line) {
        int acc, pin;
        double bal;
        string name, temp;
        stringstream ss(line);

        getline(ss, temp, '/'); stringstream(temp) >> acc;
        getline(ss, temp, '/'); stringstream(temp) >> pin;
        getline(ss, temp, '/'); stringstream(temp) >> bal;
        getline(ss, name);

        return Account(acc, name, pin, bal);
    }
};

/* ===================== 5. FileHandler ===================== */
class FileHandler {
private:
    // Helper to get time string without needing a new class
    static string getCurrentTime() {
        time_t now = time(0);
        char* dt = ctime(&now); 
        string timeStr(dt);
        return timeStr.substr(0, timeStr.length() - 1);
    }

public:
    static void save(Account acc) {
        ofstream file("accounts.txt", ios::app);
        file << acc.toFile() << endl;
        file.close();
    }

    static void logAction(int accNo, string action, double amount = 0) {
        ofstream file("transaction_history.txt", ios::app);
        file << "[" << getCurrentTime() << "] "
             << "Account: " << accNo << " | "
             << "Action: " << action;
        if (amount > 0) file << " | Amount: " << amount;
        file << endl;
        file.close();
    }

    static bool loadAccount(int accNo, Account &acc) {
        ifstream file("accounts.txt");
        string line;
        bool found = false;
        Account latestMatch; 

        while (getline(file, line)) {
            if (line.empty()) continue;
            Account temp = Account::fromFile(line);
            if (temp.getAccountNo() == accNo) {
                latestMatch = temp;
                found = true;
            }
        }
        file.close();
        if(found) acc = latestMatch;
        return found;
    }

    // NEW CHECK: Checks if a name is already taken
    static bool isNameTaken(string nameToCheck) {
        ifstream file("accounts.txt");
        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;
            Account temp = Account::fromFile(line);
            if (temp.getName() == nameToCheck) {
                file.close();
                return true; 
            }
        }
        file.close();
        return false;
    }
};

/* ===================== 6. Transaction (Abstract) ===================== */
class Transaction {
protected:
    double amount;
public:
    Transaction(double amt) { amount = amt; }
    virtual void process(Account &acc) = 0;
};

/* ===================== 7. Deposit ===================== */
class Deposit : public Transaction {
public:
    Deposit(double amt) : Transaction(amt) {}
    void process(Account &acc) {
        acc.deposit(amount);
        FileHandler::save(acc);
        FileHandler::logAction(acc.getAccountNo(), "DEPOSIT", amount);
    }
};

/* ===================== 8. Withdraw ===================== */
class Withdraw : public Transaction {
public:
    Withdraw(double amt) : Transaction(amt) {}
    void process(Account &acc) {
        acc.withdraw(amount);
        FileHandler::save(acc);
        FileHandler::logAction(acc.getAccountNo(), "WITHDRAW", amount);
    }
};

/* ===================== 9. ATM ===================== */
class ATM {
private:
    Account acc;

    int getSafeInput() {
        int value;
        cin >> value;
        if (cin.fail()) {
            cin.clear(); cin.ignore(1000, '\n');
            throw "Invalid input! Please enter a number.";
        }
        return value;
    }

public:
    void createAccount() {
        int no, pin;
        double bal;
        string name;

        // 1. Account Number Check (Must be 5 digits)
        cout << "\nEnter Account Number (5 digits): "; 
        no = getSafeInput();
        if (no < 10000 || no > 99999) {
            cout << "Error: Account Number must be 5 digits (e.g. 10001)." << endl;
            return;
        }

        // 2. Name Check (Must be Unique)
        cout << "Enter Name: "; 
        cin.ignore(); 
        getline(cin, name);
        if (FileHandler::isNameTaken(name)) {
            cout << "Error: This name is already registered! Use a different name." << endl;
            return;
        }

        // 3. PIN Check (Must be 4 digits)
        cout << "Set PIN (4 digits): "; 
        pin = getSafeInput();
        if (pin < 1000 || pin > 9999) {
            cout << "Error: PIN must be exactly 4 digits (e.g. 1234)." << endl;
            return;
        }

        cout << "Initial Balance: "; 
        cin >> bal;

        acc = Account(no, name, pin, bal);
        FileHandler::save(acc);
        FileHandler::logAction(no, "ACCOUNT CREATED", bal);

        cout << "\nAccount Created Successfully!\n";
    }

    void login() {
        int accNo, pin;
        cout << "\nEnter Account Number: "; accNo = getSafeInput();

        if (!FileHandler::loadAccount(accNo, acc)) {
            cout << "Account not found!\n";
            return;
        }

        if (acc.locked()) {
            cout << "Account is locked!\n";
            FileHandler::logAction(accNo, "LOGIN FAILED (LOCKED)");
            return;
        }

        cout << "Enter PIN: "; pin = getSafeInput();

        if (!acc.login(pin)) {
            cout << "Wrong PIN!\n";
            FileHandler::logAction(accNo, "LOGIN FAILED (WRONG PIN)");
            return;
        }

        FileHandler::logAction(accNo, "LOGIN SUCCESS");
        menu();
    }

    void menu() {
        int choice;
        double amt;
        do {
            cout << "\n===== ATM MENU (" << acc.getName() << ") =====";
            cout << "\n1. Check Balance";
            cout << "\n2. Deposit";
            cout << "\n3. Withdraw";
            cout << "\n4. Exit";
            cout << "\nChoice: ";

            try {
                choice = getSafeInput();
                if (choice == 1) {
                    cout << "\nBalance: " << acc.getBalance() << endl;
                    FileHandler::logAction(acc.getAccountNo(), "CHECK BALANCE");
                }
                else if (choice == 2) {
                    cout << "Enter amount: "; cin >> amt;
                    Deposit d(amt); d.process(acc);
                    cout << "Deposit Successful\n";
                }
                else if (choice == 3) {
                    cout << "Enter amount: "; cin >> amt;
                    Withdraw w(amt); w.process(acc);
                    cout << "Withdraw Successful\n";
                }
            }
            catch (const char* msg) {
                cout << "Error: " << msg << endl;
            }

        } while (choice != 4);
    }
};

/* ===================== MAIN ===================== */
int main() {
    ATM atm;
    int choice = 0;

    do {
        try {
            cout << "\n===== BANK MAIN MENU =====";
            cout << "\n1. Create Account";
            cout << "\n2. Login";
            cout << "\n3. Exit";
            cout << "\nChoice: ";

            cin >> choice;
            if (cin.fail()) {
                cin.clear(); cin.ignore(1000, '\n');
                throw "Invalid input!";
            }

            if (choice == 1) atm.createAccount();
            else if (choice == 2) atm.login();
        }
        catch (const char* msg) {
            cout << msg << endl;
        }

    } while (choice != 3);

    return 0;
}
