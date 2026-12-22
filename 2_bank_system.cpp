// Bank Management System (OOP: inheritance, polymorphism, exceptions, files)
// Developer: Rafia Shakeel (BSSE, 5th Semester)
// Email: rafaishakeel1209@gmail.com
// Note: yeh practice project hai; PIN file mein plain text mein save hota hai.
#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

const string RESET = "\033[0m", RED = "\033[91m", GREEN = "\033[92m",
             YELLOW = "\033[93m", BLUE = "\033[94m", CYAN = "\033[96m";

void enableColors() {
#ifdef _WIN32
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(h, &mode)) SetConsoleMode(h, mode | 0x0004);
#endif
}

string readLine(const string& msg) {
    string s;
    while (true) {
        cout << YELLOW << msg << RESET;
        if (!getline(cin, s)) exit(0);
        s.erase(remove(s.begin(), s.end(), '|'), s.end());
        if (!s.empty()) return s;
    }
}

long long readNumber(const string& msg) {
    while (true) {
        stringstream ss(readLine(msg));
        long long x;
        char extra;
        if (ss >> x && !(ss >> extra) && x >= 0 && x <= 1000000000) return x;
        cout << RED << "0 se 1,000,000,000 tak number likhein.\n" << RESET;
    }
}

class Account {
protected:
    int number;
    string name;
    int pin;
    long long balance;
public:
    Account(int n, const string& nm, int p, long long b)
        : number(n), name(nm), pin(p), balance(b) {}
    virtual ~Account() {}

    virtual string type() const = 0;
    virtual long long minimumBalance() const = 0;

    int getNumber() const { return number; }
    string getName() const { return name; }
    bool checkPin(int p) const { return p == pin; }
    long long getBalance() const { return balance; }

    void deposit(long long amount) {
        if (amount <= 0) throw invalid_argument("Amount 0 se zyada ho.");
        balance += amount;
    }

    void withdraw(long long amount) {
        if (amount <= 0) throw invalid_argument("Amount 0 se zyada ho.");
        if (balance - amount < minimumBalance())
            throw runtime_error("Kam az kam balance Rs. " +
                                to_string(minimumBalance()) + " rehna chahiye.");
        balance -= amount;
    }

    string serialize() const {
        return type() + '|' + to_string(number) + '|' + name + '|' +
               to_string(pin) + '|' + to_string(balance);
    }
};

class Savings : public Account {
public:
    using Account::Account;
    string type() const override { return "Savings"; }
    long long minimumBalance() const override { return 1000; }
};

class Current : public Account {
public:
    using Account::Account;
    string type() const override { return "Current"; }
    long long minimumBalance() const override { return 0; }
};

class Bank {
    vector<unique_ptr<Account>> accounts;
    const string file = "bank_data.txt";

    static unique_ptr<Account> make(const string& type, int n, const string& name,
                                    int pin, long long bal) {
        if (type == "Savings") return unique_ptr<Account>(new Savings(n, name, pin, bal));
        return unique_ptr<Account>(new Current(n, name, pin, bal));
    }

public:
    Bank() {
        ifstream in(file);
        string line;
        while (getline(in, line)) {
            stringstream ss(line);
            string type, n, name, pin, bal;
            if (getline(ss, type, '|') && getline(ss, n, '|') && getline(ss, name, '|') &&
                getline(ss, pin, '|') && getline(ss, bal))
                accounts.push_back(make(type, atoi(n.c_str()), name,
                                        atoi(pin.c_str()), atoll(bal.c_str())));
        }
    }

    void save() const {
        ofstream out(file);
        for (const auto& a : accounts) out << a->serialize() << '\n';
        if (!out) cout << RED << "File save nahi hui!\n" << RESET;
    }

    Account* find(long long n) {
        for (auto& a : accounts)
            if (a->getNumber() == n) return a.get();
        return nullptr;
    }

    void create() {
        string name = readLine("Account holder name: ");
        long long t = readNumber("Type (1 = Savings, 2 = Current): ");
        if (t != 1 && t != 2) throw invalid_argument("Ghalat account type.");
        long long pin = readNumber("4 digit PIN (1000-9999): ");
        if (pin < 1000 || pin > 9999) throw invalid_argument("PIN 4 digit ka ho.");
        long long first = readNumber("Pehli deposit: ");
        string type = t == 1 ? "Savings" : "Current";
        if (t == 1 && first < 1000) throw invalid_argument("Savings mein kam az kam Rs. 1000.");
        int number = accounts.empty() ? 1001 : accounts.back()->getNumber() + 1;
        accounts.push_back(make(type, number, name, (int)pin, first));
        save();
        cout << GREEN << "Account ban gaya! Account number: " << number << RESET << "\n";
    }

    Account* login() {
        Account* a = find(readNumber("Account number: "));
        long long pin = readNumber("PIN: ");
        if (!a || !a->checkPin((int)pin)) throw runtime_error("Account number ya PIN ghalat hai.");
        return a;
    }

    void transfer(Account& from) {
        Account* to = find(readNumber("Receiver account number: "));
        if (!to || to == &from) throw runtime_error("Receiver account sahi nahi.");
        long long amount = readNumber("Amount: ");
        from.withdraw(amount);
        to->deposit(amount);
        save();
        cout << GREEN << "Rs. " << amount << " " << to->getName() << " ko bhej diye.\n" << RESET;
    }
};

void session(Bank& bank, Account& a) {
    cout << GREEN << "\nWelcome, " << a.getName() << " (" << a.type() << ")\n" << RESET;
    while (true) {
        cout << BLUE << "\n1. Balance  2. Deposit  3. Withdraw  4. Transfer  0. Logout\n" << RESET;
        long long c = readNumber("Choice: ");
        try {
            if (c == 0) return;
            else if (c == 1)
                cout << CYAN << "Balance: Rs. " << a.getBalance() << RESET << "\n";
            else if (c == 2 || c == 3) {
                long long amount = readNumber("Amount: ");
                if (c == 2) a.deposit(amount);
                else a.withdraw(amount);
                bank.save();
                cout << GREEN << "Ho gaya. Naya balance: Rs. " << a.getBalance() << RESET << "\n";
            } else if (c == 4) bank.transfer(a);
            else cout << RED << "Ghalat option.\n" << RESET;
        } catch (const exception& e) {
            cout << RED << "Error: " << e.what() << RESET << "\n";
        }
    }
}

int main() {
    enableColors();
    Bank bank;
    while (true) {
        cout << CYAN << "\n======== BANK MANAGEMENT SYSTEM ========\n"
             << "      Developed by Rafia Shakeel\n" << RESET
             << "1. Create Account   2. Login   0. Exit\n";
        long long c = readNumber("Choice: ");
        try {
            if (c == 0) break;
            else if (c == 1) bank.create();
            else if (c == 2) session(bank, *bank.login());
            else cout << RED << "Ghalat option.\n" << RESET;
        } catch (const exception& e) {
            cout << RED << "Error: " << e.what() << RESET << "\n";
        }
    }
}
