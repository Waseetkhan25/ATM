# 🏧 ATM Simulation System

A console-based **ATM Simulation** built in C++ that demonstrates core Object-Oriented Programming (OOP) concepts including inheritance, encapsulation, and class composition. Users can authenticate, manage accounts, and perform banking operations through an interactive menu.

---

## 🚀 Features

- **User Authentication** — Login via username and PIN verified against a `users.txt` file
- **Deposit Money** — Add funds to any account by account number
- **Withdraw Money** — Withdraw funds with insufficient balance protection
- **Check Balance** — View current balance for any account
- **Transfer Money** — Move funds between accounts
- **Savings Account** — Supports interest rate calculation
- **Checking Account** — Supports periodic fee deduction

---

## 🧠 OOP Concepts Used

| Concept | Usage |
|---|---|
| **Encapsulation** | Private fields in `Account`, `User`, `ATM` with public getters/setters |
| **Inheritance** | `SavingsAccount` and `CheckingAccount` extend the base `Account` class |
| **Composition** | `ATM` contains a `User` and a vector of `Account` objects |
| **Abstraction** | Each class exposes only what it needs to through public methods |
| **File I/O** | User credentials are read from `users.txt` for authentication |

---

## 🗂️ Class Structure

```
ATM Simulation
│
├── Account              # Base class: deposit, withdraw, transfer, balance
│   ├── SavingsAccount   # Inherits Account; adds interest rate logic
│   └── CheckingAccount  # Inherits Account; adds monthly fee logic
│
├── Transaction          # Encapsulates a transfer between two accounts
├── User                 # Stores username and PIN
└── ATM                  # Core controller: auth, menu, and operations
```

---

## 🛠️ Requirements

- **OS:** Windows / Linux / macOS
- **Compiler:** g++ or any C++11-compatible compiler
- **Standard:** C++11 or later

---

## ⚙️ How to Compile & Run

### Using g++

```bash
g++ -o atm atm.cpp
./atm
```

### On Windows (MinGW)

```bash
g++ -o atm atm.cpp
atm.exe
```

---

## 👤 User Authentication Setup

Authentication reads credentials from a `users.txt` file in the same directory. Create this file before running:

```
users.txt
```

Each line should contain a username and PIN separated by a space:

```
alice 1234
bob 5678
admin 0000
```

> ⚠️ If `users.txt` is missing or the credentials don't match, access will be denied.

---

## 📋 Menu Options

```
1. Deposit
2. Withdraw
3. Check Balance
4. Money Transfer
5. Exit
```

---

## 🏦 Default Accounts (Hardcoded)

Two accounts are preloaded when the ATM starts:

| Account No. | Holder  | Type     | Balance  | Rate / Fee |
|-------------|---------|----------|----------|------------|
| 1           | waseet  | Savings  | $1000.00 | 1.5% interest |
| 2           | hateez  | Checking | $2000.00 | $5.00 fee |

---

## ⚠️ Known Limitations

- Accounts are **hardcoded** — no support for creating new accounts at runtime
- The `transferMoney()` function currently only withdraws from the source account; the destination deposit is not linked in the menu flow
- The `do-while` loop in `displayMenu()` exits on choice `4` (Transfer) instead of `5` (Exit) — a minor bug
- PIN and username are stored in **plain text** — not suitable for real-world use
- No transaction history or logging

---

## 👨‍💻 Author

Built as an Object-Oriented Programming project in C++.

---

## 📄 License

This project is open-source and free to use for educational purposes.
