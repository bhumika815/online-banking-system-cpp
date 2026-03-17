#include <iostream>
#include <fstream>
#include <map>
#include <limits>
#include <ctime>
using namespace std;

// User Class
class User {
private:
    string name;
    int accountNumber;
    string password;

public:
    User(string n = "", int acc = 0, string pass = "") : name(n), accountNumber(acc), password(pass) {}

    void displayUser() const {
        cout << "Account Holder: " << name << endl;
        cout << "Account Number: " << accountNumber << endl;
    }

    int getAccountNumber() const { return accountNumber; }
    string getName() const { return name; }
    bool verifyPassword(const string &pass) const { return password == pass; }
};

// BankAccount Class
class BankAccount {
private:
    double balance;
    string filename;
    string historyFile;
    double interestRate;

public:
    BankAccount(int accountNumber = 0) {
        balance = 0.0;
        interestRate = 0.02; // 2% interest rate
        filename = "account_" + to_string(accountNumber) + ".txt";
        historyFile = "transactions_" + to_string(accountNumber) + ".txt";
        loadBalance();
    }

    void deposit(double amount) {
        if (amount <= 0) {
            cout << "Invalid deposit amount!" << endl;
            return;
        }
        balance += amount;
        saveBalance();
        saveTransaction("Deposit", amount);
        cout << "Deposited: " << amount << " | New Balance: " << balance << endl;
    }

    bool withdraw(double amount) {
        if (amount <= 0) {
            cout << "Invalid withdrawal amount!" << endl;
            return false;
        }
        if (amount > balance) {
            cout << "Insufficient Balance!" << endl;
            return false;
        }
        balance -= amount;
        saveBalance();
        saveTransaction("Withdraw", amount);
        cout << "Withdrawn: " << amount << " | Remaining Balance: " << balance << endl;
        return true;
    }

    double getBalance() const { return balance; }

    void saveBalance() {
        ofstream file(filename);
        if (file.is_open()) {
            file << balance;
            file.close();
        } else {
            cerr << "Error saving balance to file!" << endl;
        }
    }

    void loadBalance() {
        ifstream file(filename);
        if (file.is_open()) {
            file >> balance;
            file.close();
        }
    }

    void saveTransaction(const string &type, double amount) {
        ofstream file(historyFile, ios::app);
        time_t now = time(0);
        char* dt = ctime(&now);
        if (file.is_open()) {
            file << dt << " - " << type << " " << amount << " | Balance: " << balance << endl;
            file.close();
        } else {
            cerr << "Error saving transaction!" << endl;
        }
    }

    void showTransactionHistory() const {
        ifstream file(historyFile);
        string line;
        if (file.is_open()) {
            cout << "\nTransaction History:\n";
            while (getline(file, line)) {
                cout << line << endl;
            }
            file.close();
        } else {
            cout << "No transaction history found!" << endl;
        }
    }

    void applyInterest() {
        double interest = balance * interestRate;
        balance += interest;
        saveBalance();
        saveTransaction("Interest", interest);
        cout << "Interest applied: " << interest << " | New Balance: " << balance << endl;
    }
};

// Data Storage for Users and Accounts
map<int, User> users;
map<int, BankAccount> accounts;

// Function to Create Users
void createUser(const string &name, int accountNumber, const string &password) {
    if (users.find(accountNumber) != users.end()) {
        cout << "Account with this number already exists!" << endl;
        return;
    }
    users[accountNumber] = User(name, accountNumber, password);
    accounts[accountNumber] = BankAccount(accountNumber);
    cout << "Account created successfully for " << name << " with Account Number: " << accountNumber << endl;
}

// Function to Display Menu
void displayMenu() {
    cout << "\n===== Online Banking System =====" << endl;
    cout << "1. Deposit Money" << endl;
    cout << "2. Withdraw Money" << endl;
    cout << "3. Check Balance" << endl;
    cout << "4. Transfer Money" << endl;
    cout << "5. View Transaction History" << endl;
    cout << "6. Apply Interest" << endl;
    cout << "7. Create New Account" << endl;
    cout << "8. Delete Account" << endl;
    cout << "9. Exit" << endl;
    cout << "Enter your choice: ";
}

int main() {
    // Initial Users
createUser("Neha", 1001, "pass123");
createUser("Bhumi", 1002, "bhumipass");

    // Login System
    int accNum;
    string password;
    cout << "Enter Account Number to Login: ";
    cin >> accNum;

    if (users.find(accNum) == users.end()) {
        cout << "Invalid Account Number!" << endl;
        return 0;
    }

    cout << "Enter Password: ";
    cin >> password;

    if (!users[accNum].verifyPassword(password)) {
        cout << "Incorrect password!" << endl;
        return 0;
    }

    User user = users[accNum];
    BankAccount &account = accounts[accNum];

    cout << "Welcome, " << user.getName() << "!\n";

    // Menu System
    int choice;
    double amount;
    do {
        displayMenu();
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1:
                cout << "Enter deposit amount: ";
                cin >> amount;
                account.deposit(amount);
                break;
            case 2:
                cout << "Enter withdrawal amount: ";
                cin >> amount;
                account.withdraw(amount);
                break;
            case 3:
                cout << "Current Balance: " << account.getBalance() << endl;
                break;
            case 4: {
                int toAccNum;
                cout << "Enter recipient account number: ";
                cin >> toAccNum;
                if (accounts.find(toAccNum) == accounts.end()) {
                    cout << "Recipient not found!" << endl;
                } else {
                    cout << "Enter transfer amount: ";
                    cin >> amount;
                    if (account.withdraw(amount)) {
                        accounts[toAccNum].deposit(amount);
                        cout << "Transfer Successful!" << endl;
                    } else {
                        cout << "Transfer Failed!" << endl;
                    }
                }
                break;
            }
            case 5:
                account.showTransactionHistory();
                break;
            case 6:
                account.applyInterest();
                break;
            case 7: {
                string newName, newPassword;
                int newAccNum;
                cout << "Enter new user's name: ";
                cin.ignore();
                getline(cin, newName);
                cout << "Enter new account number: ";
                cin >> newAccNum;
                cout << "Set a password: ";
                cin >> newPassword;
                createUser(newName, newAccNum, newPassword);
                break;
            }
            case 8: {
                cout << "Are you sure you want to delete your account? (yes/no): ";
                string confirmation;
                cin >> confirmation;
                if (confirmation == "yes") {
                    users.erase(accNum);
                    accounts.erase(accNum);
                    cout << "Account deleted successfully." << endl;
                    choice = 9;
                }
                break;
            }
            case 9:
                cout << "Exiting..." << endl;
                break;
            default:
                cout << "Invalid choice! Try again." << endl;
        }
    } while (choice != 9);

    return 0;
}
