# ATM Banking System (C++)

This project is a **console-based ATM Banking System** developed in C++.  
It demonstrates **object-oriented programming concepts** such as inheritance, composition, abstraction, and file handling. Users can create accounts, deposit, withdraw, and check balance. All transactions are logged automatically.

---

## 🧩 Features

- **Create Account**
  - 5-digit unique account number
  - Unique customer name
  - 4-digit PIN for security
  - Initial balance setup

- **Login System**
  - Secure PIN verification
  - Account locks after 3 incorrect attempts
  - Transaction logging for every login attempt

- **ATM Operations**
  - Check balance
  - Deposit money
  - Withdraw money
  - Exit menu

- **File Handling**
  - Saves account details in `accounts.txt`
  - Transaction history saved in `transaction_history.txt`
  - Verifies unique account names

- **Error Handling**
  - Input validation (numbers only)
  - Balance check before withdrawal
  - Invalid deposit check

---

## 🛠 Skills and Concepts Used

- Object-Oriented Programming (C++)
  - Classes, Inheritance, Composition, Abstraction
- File I/O (`fstream`)
- String Manipulation (`stringstream`)
- Error Handling
- Time functions (`ctime`) for transaction logging
- Basic ATM logic simulation

---

## 📁 How to Run

1. **Clone or download** the repository:
   ```bash
   git clone https://github.com/yourusername/atm-banking-system.git
