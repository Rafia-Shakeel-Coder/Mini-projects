// Library Management System
// Developer: Rafia Shakeel (BSSE, 5th Semester)
// Email: rafaishakeel1209@gmail.com
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

const string RESET = "\033[0m", RED = "\033[91m", GREEN = "\033[92m",
             YELLOW = "\033[93m", CYAN = "\033[96m", PINK = "\033[95m";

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
        // '|' file mein separator hai, is liye hata dete hain
        s.erase(remove(s.begin(), s.end(), '|'), s.end());
        if (!s.empty()) return s;
        cout << RED << "Khali nahi chhor sakte.\n" << RESET;
    }
}

int readInt(const string& msg) {
    while (true) {
        stringstream ss(readLine(msg));
        int x;
        char extra;
        if (ss >> x && !(ss >> extra) && x >= 0) return x;
        cout << RED << "Sahi number likhein.\n" << RESET;
    }
}

string lower(string s) {
    for (char& c : s) c = (char)tolower((unsigned char)c);
    return s;
}

struct Book {
    int id;
    string title, author, borrower;  // borrower "-" ho to book available hai
    bool available() const { return borrower == "-"; }
};

class Library {
    vector<Book> books;
    const string file = "library_data.txt";

    Book* find(int id) {
        for (auto& b : books)
            if (b.id == id) return &b;
        return nullptr;
    }

    void save() const {
        ofstream out(file);
        for (const auto& b : books)
            out << b.id << '|' << b.title << '|' << b.author << '|' << b.borrower << '\n';
        if (!out) cout << RED << "File save nahi hui!\n" << RESET;
    }

    void load() {
        ifstream in(file);
        string line;
        while (getline(in, line)) {
            stringstream ss(line);
            string id;
            Book b;
            if (getline(ss, id, '|') && getline(ss, b.title, '|') &&
                getline(ss, b.author, '|') && getline(ss, b.borrower)) {
                b.id = atoi(id.c_str());
                books.push_back(b);
            }
        }
    }

    static void header() {
        cout << CYAN << left << setw(6) << "ID" << setw(28) << "Title"
             << setw(22) << "Author" << "Status\n" << string(70, '-') << RESET << "\n";
    }

    static void row(const Book& b) {
        cout << left << setw(6) << b.id << setw(28) << b.title.substr(0, 26)
             << setw(22) << b.author.substr(0, 20)
             << (b.available() ? GREEN + "Available" : RED + "Issued: " + b.borrower)
             << RESET << "\n";
    }

public:
    Library() { load(); }

    void add() {
        int id = readInt("Book ID: ");
        if (find(id)) { cout << RED << "Yeh ID pehle se hai.\n" << RESET; return; }
        Book b{id, readLine("Title: "), readLine("Author: "), "-"};
        books.push_back(b);
        save();
        cout << GREEN << "Book add ho gayi.\n" << RESET;
    }

    void showAll() const {
        if (books.empty()) { cout << YELLOW << "Library khali hai.\n" << RESET; return; }
        vector<Book> sorted = books;
        sort(sorted.begin(), sorted.end(), [](const Book& a, const Book& b) {
            return lower(a.title) < lower(b.title);
        });
        header();
        for (const auto& b : sorted) row(b);
    }

    void search() const {
        string key = lower(readLine("Title ya author: "));
        vector<Book> found;
        for (const auto& b : books)
            if (lower(b.title).find(key) != string::npos ||
                lower(b.author).find(key) != string::npos)
                found.push_back(b);
        if (found.empty()) { cout << RED << "Kuch nahi mila.\n" << RESET; return; }
        header();
        for (const auto& b : found) row(b);
    }

    void issueOrReturn(bool issue) {
        Book* b = find(readInt("Book ID: "));
        if (!b) { cout << RED << "Book nahi mili.\n" << RESET; return; }
        if (issue != b->available()) {
            cout << RED << (issue ? "Book pehle se issued hai.\n" : "Book issued nahi thi.\n") << RESET;
            return;
        }
        b->borrower = "-";
        if (issue) {
            string name = readLine("Student name: ");
            if (name == "-") { cout << RED << "Sahi naam likhein.\n" << RESET; return; }
            b->borrower = name;
        }
        save();
        cout << GREEN << (issue ? "Book issue ho gayi.\n" : "Book wapas aa gayi.\n") << RESET;
    }

    void remove_() {
        Book* b = find(readInt("Book ID: "));
        if (!b) { cout << RED << "Book nahi mili.\n" << RESET; return; }
        if (!b->available()) { cout << RED << "Issued book delete nahi ho sakti.\n" << RESET; return; }
        books.erase(books.begin() + (b - &books[0]));
        save();
        cout << GREEN << "Book delete ho gayi.\n" << RESET;
    }

    void stats() const {
        int issued = (int)count_if(books.begin(), books.end(),
                                   [](const Book& b) { return !b.available(); });
        cout << CYAN << "Total: " << books.size() << GREEN << "  Available: "
             << books.size() - issued << RED << "  Issued: " << issued << RESET << "\n";
    }
};

int main() {
    enableColors();
    Library lib;
    while (true) {
        cout << PINK << "\n========== LIBRARY MANAGEMENT SYSTEM ==========\n"
             << "        Developed by Rafia Shakeel\n" << RESET
             << "1. Add Book     2. Show All     3. Search\n"
             << "4. Issue Book   5. Return Book  6. Delete Book\n"
             << "7. Statistics   0. Exit\n";
        switch (readInt("Choice: ")) {
            case 1: lib.add(); break;
            case 2: lib.showAll(); break;
            case 3: lib.search(); break;
            case 4: lib.issueOrReturn(true); break;
            case 5: lib.issueOrReturn(false); break;
            case 6: lib.remove_(); break;
            case 7: lib.stats(); break;
            case 0: cout << GREEN << "Allah Hafiz!\n" << RESET; return 0;
            default: cout << RED << "Ghalat option.\n" << RESET;
        }
    }
}
