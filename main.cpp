// Bank Account System
// Deposit, withdraw and transfer between accounts, and keep a log
// of every operation in a file.

#include <exception>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

const string ACCOUNTS_FILE = "accounts.txt";
const string LOG_FILE = "transactions.txt";

struct Account {
    int number;
    string owner;
    double balance;
};

vector<Account> accounts;

// Reads a whole number inside [low, high]. Returns false at end of input.
bool readInt(const string &prompt, int low, int high, int &value) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) {
            return false;
        }
        if (line.empty()) {
            continue;
        }
        try {
            size_t used = 0;
            int parsed = stoi(line, &used);
            if (used == line.size() && parsed >= low && parsed <= high) {
                value = parsed;
                return true;
            }
        } catch (const exception &) {
            // reported below
        }
        cout << "  Invalid input: enter a whole number from " << low
             << " to " << high << ".\n";
    }
}

// Reads a decimal number inside [low, high]. Returns false at end of input.
bool readDouble(const string &prompt, double low, double high, double &value) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) {
            return false;
        }
        if (line.empty()) {
            continue;
        }
        try {
            size_t used = 0;
            double parsed = stod(line, &used);
            if (used == line.size() && parsed >= low && parsed <= high) {
                value = parsed;
                return true;
            }
        } catch (const exception &) {
            // reported below
        }
        cout << "  Invalid input: enter a number from " << low
             << " to " << high << ".\n";
    }
}

// Reads a line that cannot be empty.
bool readText(const string &prompt, string &value) {
    while (true) {
        cout << prompt;
        if (!getline(cin, value)) {
            return false;
        }
        if (!value.empty()) {
            return true;
        }
        cout << "  This field cannot be empty.\n";
    }
}

string money(double amount) {
    ostringstream text;
    text << fixed << setprecision(2) << amount;
    return text.str();
}

// Position of the account with this number, or -1 when there is none.
int findAccount(int number) {
    for (size_t i = 0; i < accounts.size(); ++i) {
        if (accounts[i].number == number) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void logOperation(const string &text) {
    ofstream out(LOG_FILE, ios::app);
    if (!out) {
        cout << "  Warning: could not write to " << LOG_FILE << ".\n";
        return;
    }
    out << text << "\n";
}

void printHeader() {
    cout << left << setw(10) << "Account" << setw(28) << "Owner"
         << right << setw(14) << "Balance" << "\n";
    cout << string(52, '-') << "\n";
}

void printAccount(const Account &account) {
    cout << left << setw(10) << account.number << setw(28) << account.owner
         << right << setw(14) << money(account.balance) << "\n";
}

void showAccounts() {
    if (accounts.empty()) {
        cout << "There are no accounts yet.\n";
        return;
    }
    printHeader();
    for (const Account &account : accounts) {
        printAccount(account);
    }
}

void createAccount() {
    Account account;
    cout << "\nNew account\n";
    if (!readInt("  Account number: ", 1, 999999, account.number)) {
        return;
    }
    if (findAccount(account.number) != -1) {
        cout << "  This account number is already used.\n";
        return;
    }
    if (!readText("  Owner name: ", account.owner)) {
        return;
    }
    if (account.owner.find('|') != string::npos) {
        cout << "  The name cannot contain the '|' character.\n";
        return;
    }
    if (!readDouble("  Opening balance (0 or more): ", 0.0, 1000000000.0, account.balance)) {
        return;
    }
    accounts.push_back(account);
    cout << "  Account " << account.number << " created.\n";
    logOperation("OPEN " + to_string(account.number) + " " + account.owner +
                 " balance=" + money(account.balance));
}

void deposit() {
    int number = 0;
    if (!readInt("  Account number: ", 1, 999999, number)) {
        return;
    }
    int index = findAccount(number);
    if (index == -1) {
        cout << "  No account with this number.\n";
        return;
    }
    double amount = 0.0;
    if (!readDouble("  Amount to deposit: ", 0.01, 1000000000.0, amount)) {
        return;
    }
    accounts[index].balance += amount;
    cout << "  Deposited " << money(amount) << ". New balance: "
         << money(accounts[index].balance) << "\n";
    logOperation("DEPOSIT " + to_string(number) + " " + money(amount) +
                 " balance=" + money(accounts[index].balance));
}

void withdraw() {
    int number = 0;
    if (!readInt("  Account number: ", 1, 999999, number)) {
        return;
    }
    int index = findAccount(number);
    if (index == -1) {
        cout << "  No account with this number.\n";
        return;
    }
    double amount = 0.0;
    if (!readDouble("  Amount to withdraw: ", 0.01, 1000000000.0, amount)) {
        return;
    }
    if (amount > accounts[index].balance) {
        cout << "  Not enough money. Balance is " << money(accounts[index].balance) << ".\n";
        return;
    }
    accounts[index].balance -= amount;
    cout << "  Withdrew " << money(amount) << ". New balance: "
         << money(accounts[index].balance) << "\n";
    logOperation("WITHDRAW " + to_string(number) + " " + money(amount) +
                 " balance=" + money(accounts[index].balance));
}

void transfer() {
    int fromNumber = 0;
    int toNumber = 0;
    if (!readInt("  From account: ", 1, 999999, fromNumber)) {
        return;
    }
    if (!readInt("  To account: ", 1, 999999, toNumber)) {
        return;
    }
    if (fromNumber == toNumber) {
        cout << "  Cannot transfer to the same account.\n";
        return;
    }
    int from = findAccount(fromNumber);
    int to = findAccount(toNumber);
    if (from == -1 || to == -1) {
        cout << "  One of the accounts does not exist.\n";
        return;
    }
    double amount = 0.0;
    if (!readDouble("  Amount to transfer: ", 0.01, 1000000000.0, amount)) {
        return;
    }
    if (amount > accounts[from].balance) {
        cout << "  Not enough money. Balance is " << money(accounts[from].balance) << ".\n";
        return;
    }
    accounts[from].balance -= amount;
    accounts[to].balance += amount;
    cout << "  Transferred " << money(amount) << " from " << fromNumber
         << " to " << toNumber << ".\n";
    logOperation("TRANSFER " + to_string(fromNumber) + "->" + to_string(toNumber) + " " +
                 money(amount) + " balance=" + money(accounts[from].balance));
}

void showLog() {
    ifstream in(LOG_FILE);
    if (!in) {
        cout << "No operations have been logged yet.\n";
        return;
    }
    cout << "\nTransaction log (" << LOG_FILE << ")\n";
    string line;
    int count = 0;
    while (getline(in, line)) {
        if (!line.empty()) {
            cout << "  " << line << "\n";
            ++count;
        }
    }
    cout << count << " operation(s).\n";
}

void saveAccounts() {
    ofstream out(ACCOUNTS_FILE);
    if (!out) {
        cout << "Could not open " << ACCOUNTS_FILE << " for writing.\n";
        return;
    }
    for (const Account &account : accounts) {
        out << account.number << '|' << account.owner << '|'
            << fixed << setprecision(2) << account.balance << "\n";
    }
    out.close();
    cout << "Saved " << accounts.size() << " account(s) to " << ACCOUNTS_FILE << ".\n";
}

void loadAccounts() {
    ifstream in(ACCOUNTS_FILE);
    if (!in) {
        cout << "No saved accounts yet (" << ACCOUNTS_FILE << "), starting empty.\n";
        return;
    }
    vector<Account> loaded;
    string line;
    while (getline(in, line)) {
        if (line.empty()) {
            continue;
        }
        size_t first = line.find('|');
        size_t second = (first == string::npos) ? string::npos : line.find('|', first + 1);
        if (first == string::npos || second == string::npos) {
            continue; // skip a damaged line instead of crashing
        }
        try {
            Account account;
            account.number = stoi(line.substr(0, first));
            account.owner = line.substr(first + 1, second - first - 1);
            account.balance = stod(line.substr(second + 1));
            loaded.push_back(account);
        } catch (const exception &) {
            continue; // skip a line with a bad number
        }
    }
    accounts = loaded;
    cout << "Loaded " << accounts.size() << " account(s) from " << ACCOUNTS_FILE << ".\n";
}

int main() {
    cout << "Bank Account System\n";
    cout << "===================\n\n";
    loadAccounts();

    bool running = true;
    while (running) {
        cout << "\n1) Create account\n"
             << "2) Deposit\n"
             << "3) Withdraw\n"
             << "4) Transfer\n"
             << "5) Show accounts\n"
             << "6) Show transaction log\n"
             << "0) Exit\n";
        int choice = -1;
        if (!readInt("Choice: ", 0, 6, choice)) {
            break;
        }
        switch (choice) {
            case 1:
                createAccount();
                break;
            case 2:
                deposit();
                break;
            case 3:
                withdraw();
                break;
            case 4:
                transfer();
                break;
            case 5:
                showAccounts();
                break;
            case 6:
                showLog();
                break;
            case 0:
                saveAccounts();
                running = false;
                break;
            default:
                break;
        }
    }

    cout << "Bye.\n";
    return 0;
}
