#include <iostream>
#include <string>
#include <vector>
#include <fstream>

using namespace std;

class Account {
private:
    int accountNumber;
    string holderName;
    double balance;
    char accountType;
public:
    Account(int accNumber, string holderName, double initialBalance, char accType) 
        : accountNumber(accNumber), holderName(holderName), balance(initialBalance), accountType(accType) {}

    void deposit(double amount) {
        balance += amount;
    }

    void withdraw(double amount) {
        if (amount <= balance) {
            balance -= amount;
        } else {
            cout << "Insufficient balance" << endl;
        }
    }

    void transfer(double amount, Account &destinationAccount) {
        if (amount <= balance) {
            balance -= amount;
            destinationAccount.deposit(amount);
        }
    }

    int getAccountNumber() const {
        return accountNumber;
    }

    double getBalance() const {
        return balance;
    }

    void displayBalance() const {
        cout << "Account Balance: " << balance << endl;
    }
};

class SavingsAccount : public Account {
private:
    double interestRate;
public:
    SavingsAccount(int accNumber, string holderName, double initialBalance, double rate) 
        : Account(accNumber, holderName, initialBalance, 'S'), interestRate(rate) {}

    void addInterest() {
        double interest = getBalance() * interestRate / 100;
        deposit(interest);
    }
};

class CheckingAccount : public Account {
private:
    double fee;
public:
    CheckingAccount(int accNumber, string holderName, double initialBalance, double rfee) 
        : Account(accNumber, holderName, initialBalance, 'C'), fee(rfee) {}

    void deductFee() {
        withdraw(fee);
    }
};

class Transaction {
private:
    Account &sourceAccount;
    Account &destinationAccount;
    double amount;
public:
    Transaction(Account &source, Account &destination, double Tamount) 
        : sourceAccount(source), destinationAccount(destination), amount(Tamount) {}

    void execute() {
        sourceAccount.transfer(amount, destinationAccount);
    }
};

class User {
private:
    string username;
    int pin;
public:
    void setUsername(string uname) {
        username = uname;
    }

    void setPin(int p) {
        pin = p;
    }

    string getUsername() const {
        return username;
    }

    int getPin() const {
        return pin;
    }
};

class ATM {
private:
    User user;
    vector<Account> accounts;
public:
    ATM(User u) : user(u) {
        
        accounts.push_back(SavingsAccount(1, "waseet", 1000.0, 1.5));
        accounts.push_back(CheckingAccount(2, "hateez", 2000.0, 5.0));
    }

    void authenticateUser() {
        string uname;
        int pin;
        cout << "Enter username: ";
        cin >> uname;
        cout << "Enter PIN: ";
        cin >> pin;

        ifstream file("users.txt");
        if (file.is_open()) {
            string storedUsername;
            int storedPin;
            bool authenticated = false;
            while (file >> storedUsername >> storedPin) {
                if (uname == storedUsername && pin == storedPin) {
                    authenticated = true;
                    break;
                }
            }
            file.close();
            if (authenticated) {
                cout << "Authentication successful!" << endl;
                displayMenu();
            } else {
                cout << "Invalid username or PIN." << endl;
            }
        } else {
            cout << "Error opening file." << endl;
        }
    }

    void displayMenu() {
        int choice;
        do {
            cout << "Welcome to the ATM!" << endl;
            cout << "1. Deposit" << endl;
            cout << "2. Withdraw" << endl;
            cout << "3. Check Balance" << endl;
            cout << "4. Money transferred" <<endl;
            cout << "5. Exit" << endl;
            cout << "Enter your choice: ";
            cin >> choice;

            switch (choice) {
                case 1:
                    depositMoney();
                    break;
                case 2:
                    withdrawMoney();
                    break;
                case 3:
                    checkBalance();
                    break;
                case 4:
				    transferMoney();
					break;    
                case 5:
                    cout << "Exiting..." << endl;
                    break;
                default:
                    cout << "Invalid choice. Please try again." << endl;
            }
        } while (choice != 4);
    }

    void depositMoney() {
        int accNumber;
        double amount;
        cout << "Enter account number: ";
        cin >> accNumber;
        cout << "Enter amount to deposit: ";
        cin >> amount;

        for (int i = 0; i < accounts.size(); ++i) {
            if (accounts[i].getAccountNumber() == accNumber) {
                accounts[i].deposit(amount);
                cout << "Amount deposited successfully." << endl;
                return;
            }
        }
        cout << "Account not found." << endl;
    }

    void withdrawMoney() {
        int accNumber;
        double amount;
        cout << "Enter account number: ";
        cin >> accNumber;
        cout << "Enter amount to withdraw: ";
        cin >> amount;

        for (int i = 0; i < accounts.size(); ++i) {
            if (accounts[i].getAccountNumber() == accNumber) {
                accounts[i].withdraw(amount);
                cout << "Amount withdrawn successfully." << endl;
                return;
            }
        }
        cout << "Account not found." << endl;
    }

    void checkBalance() {
        int accNumber;
        cout << "Enter account number: ";
        cin >> accNumber;

        for (int i = 0; i < accounts.size(); ++i) {
            if (accounts[i].getAccountNumber() == accNumber) {
                accounts[i].displayBalance();
                return;
            }
        }
        cout << "Account not found." << endl;
    }
    void transferMoney(){
    	int accNumber;
    	double amount;
    	cout<<"Enter account number: ";
    	cin>>accNumber;
    	cout<<"Enter amount to transfer:  ";
    	cin>>amount;
    	
    	for (int i = 0; i < accounts.size(); ++i) {
            if (accounts[i].getAccountNumber() == accNumber) {
                accounts[i].withdraw(amount);
                cout << "Amount transferred successfully." << endl;
                return;
            }
        }
        cout << "Account not found." << endl;
    	
	}
    
};

int main() {
    User user; 
    ATM atm(user);
    atm.authenticateUser();
}

