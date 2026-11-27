#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Book {
    int id;
    string title;
    string author;
    int year;
    vector<string> categories;
    string description;
};

struct User {
    string username;
    string password;
    string role; // "ADMIN" or "USER"
};

struct Summary {
    int id;
    int bookId;
    string authorUsername;
    string text;
};

struct Report {
    int id;
    string reporter;
    string reason;
    int summaryId;
    string status; // "pending", "reviewed", "dismissed", "content removed"
};

class BookShelfApp {
private:
    vector<Book> books;
    vector<User> users;
    vector<Summary> summaries;
    vector<Report> reports;
    User* currentUser = nullptr;

    string toLowerStr(string s) {
        for (char& c : s) {
            if (c >= 'A' && c <= 'Z') c = char(c - 'A' + 'a');
        }
        return s;
    }

    string trimStr(const string& s) {
        size_t start = s.find_first_not_of(" \t\r\n");
        if (start == string::npos) return "";
        size_t end = s.find_last_not_of(" \t\r\n");
        return s.substr(start, end - start + 1);
    }

    vector<string> splitByPipe(const string& line) {
        vector<string> parts;
        size_t start = 0, pos = 0;
        while ((pos = line.find('|', start)) != string::npos) {
            parts.push_back(line.substr(start, pos - start));
            start = pos + 1;
        }
        parts.push_back(line.substr(start));
        return parts;
    }

    vector<string> splitByComma(const string& text) {
        vector<string> items;
        size_t start = 0, pos = 0;
        while ((pos = text.find(',', start)) != string::npos) {
            string item = trimStr(text.substr(start, pos - start));
            if (!item.empty()) items.push_back(item);
            start = pos + 1;
        }
        string last = trimStr(text.substr(start));
        if (!last.empty()) items.push_back(last);
        return items;
    }

    string joinByComma(const vector<string>& items) {
        string out;
        for (size_t i = 0; i < items.size(); ++i) {
            if (i > 0) out += ", ";
            out += items[i];
        }
        return out;
    }

public:
    BookShelfApp() {
        loadUsers();
        loadBooks();
        if (summaries.empty()) {
            summaries.push_back({1, 1, "user", "An inspiring journey following a young shepherd in search of his treasure."});
        }
    }

    void loadUsers() {
        users.clear();
        ifstream in("users.txt");
        string line;
        while (getline(in, line)) {
            line = trimStr(line);
            if (line.empty()) continue;
            auto parts = splitByPipe(line);
            if (parts.size() >= 3) {
                users.push_back({trimStr(parts[0]), trimStr(parts[1]), trimStr(parts[2])});
            }
        }
        in.close();

        ensureDefaultUser("admin", "admin123", "ADMIN");
        ensureDefaultUser("admin2", "admin1234", "ADMIN");
        ensureDefaultUser("user", "user123", "USER");
        saveUsers();
    }

    void ensureDefaultUser(const string& u, const string& p, const string& r) {
        for (const auto& existing : users) {
            if (existing.username == u) return;
        }
        users.push_back({u, p, r});
    }

    void saveUsers() {
        ofstream out("users.txt");
        for (const auto& u : users) {
            out << u.username << "|" << u.password << "|" << u.role << "\n";
        }
        out.close();
    }

    void loadBooks() {
        books.clear();
        ifstream in("books.txt");
        string line;
        while (getline(in, line)) {
            line = trimStr(line);
            if (line.empty()) continue;
            auto parts = splitByPipe(line);
            if (parts.size() >= 5) {
                Book b;
                b.id = stoi(trimStr(parts[0]));
                b.title = trimStr(parts[1]);
                b.author = trimStr(parts[2]);
                b.year = stoi(trimStr(parts[3]));
                b.categories = splitByComma(parts[4]);
                b.description = (parts.size() >= 6) ? trimStr(parts[5]) : "";
                books.push_back(b);
            }
        }
        in.close();

        if (books.empty()) {
            books.push_back({1, "The Alchemist", "Paulo Coelho", 1988, {"Fiction", "Philosophy"}, "A story about following your personal legend and dreams."});
            books.push_back({2, "Clean Code", "Robert C. Martin", 2008, {"Software Engineering", "Technology"}, "A handbook of agile software craftsmanship and best practices."});
            books.push_back({3, "1984", "George Orwell", 1949, {"Dystopian", "Classics"}, "A haunting novel exploring totalitarian control and surveillance."});
            saveBooks();
        }
    }

    void saveBooks() {
        ofstream out("books.txt");
        for (const auto& b : books) {
            out << b.id << "|" << b.title << "|" << b.author << "|" << b.year << "|"
                << joinByComma(b.categories) << "|" << b.description << "\n";
        }
        out.close();
    }

    bool login(const string& username, const string& password) {
        for (auto& u : users) {
            if (u.username == username && u.password == password) {
                currentUser = &u;
                return true;
            }
        }
        return false;
    }

    bool registerUser(const string& username, const string& password) {
        string cleanU = trimStr(username);
        string cleanP = trimStr(password);
        if (cleanU.empty() || cleanP.empty()) return false;

        for (const auto& u : users) {
            if (toLowerStr(u.username) == toLowerStr(cleanU)) {
                return false;
            }
        }
        users.push_back({cleanU, cleanP, "USER"});
        saveUsers();
        currentUser = &users.back();
        return true;
    }

    void logout() {
        currentUser = nullptr;
    }

    bool isAdmin() const {
        return currentUser != nullptr && currentUser->role == "ADMIN";
    }

    void listBooks() {
        cout << "\n=== Book Catalog ===\n";
        if (books.empty()) {
            cout << "No books available.\n";
            return;
        }
        for (const auto& b : books) {
            cout << "[" << b.id << "] " << b.title << " - " << b.author
                 << " (" << b.year << ") | Categories: " << joinByComma(b.categories) << "\n";
        }
    }

    void viewBookDetails(int bookId) {
        for (const auto& b : books) {
            if (b.id == bookId) {
                cout << "\n--- Book Details ---\n";
                cout << "Title: " << b.title << "\n";
                cout << "Author: " << b.author << "\n";
                cout << "Year: " << b.year << "\n";
                cout << "Categories: " << joinByComma(b.categories) << "\n";
                cout << "Description: " << b.description << "\n";
                cout << "--- Summaries ---\n";
                bool foundSummary = false;
                for (const auto& s : summaries) {
                    if (s.bookId == bookId) {
                        foundSummary = true;
                        cout << "  * [Summary #" << s.id << "] by " << s.authorUsername << ": " << s.text << "\n";
                    }
                }
                if (!foundSummary) cout << "  No summaries for this book yet.\n";
                return;
            }
        }
        cout << "Book not found.\n";
    }

    void searchBooks(const string& keyword) {
        string q = toLowerStr(trimStr(keyword));
        cout << "\n=== Search Results for: " << keyword << " ===\n";
        bool any = false;
        for (const auto& b : books) {
            if (toLowerStr(b.title).find(q) != string::npos ||
                toLowerStr(b.author).find(q) != string::npos) {
                cout << "[" << b.id << "] " << b.title << " - " << b.author << "\n";
                any = true;
            }
        }
        if (!any) cout << "No matching books found.\n";
    }

    void addBook() {
        if (!isAdmin()) {
            cout << "Only administrators can add books.\n";
            return;
        }
        cin.ignore();
        Book b;
        b.id = books.empty() ? 1 : (books.back().id + 1);
        cout << "Book title: ";
        getline(cin, b.title);
        cout << "Author name: ";
        getline(cin, b.author);
        cout << "Publication year: ";
        cin >> b.year;
        cin.ignore();

        string catsLine;
        cout << "Categories (comma-separated, e.g. Fiction, History): ";
        getline(cin, catsLine);
        b.categories = splitByComma(catsLine);
        if (b.categories.empty()) b.categories.push_back("General");

        cout << "Description: ";
        getline(cin, b.description);

        books.push_back(b);
        saveBooks();
        cout << "Book added successfully.\n";
    }

    void editBook(int bookId) {
        if (!isAdmin()) {
            cout << "Only administrators can edit books.\n";
            return;
        }
        for (auto& b : books) {
            if (b.id == bookId) {
                cin.ignore();
                string input;
                cout << "New title (" << b.title << "): ";
                getline(cin, input);
                if (!trimStr(input).empty()) b.title = trimStr(input);

                cout << "New author (" << b.author << "): ";
                getline(cin, input);
                if (!trimStr(input).empty()) b.author = trimStr(input);

                cout << "New year (" << b.year << "): ";
                getline(cin, input);
                if (!trimStr(input).empty()) b.year = stoi(trimStr(input));

                cout << "New categories (" << joinByComma(b.categories) << "): ";
                getline(cin, input);
                if (!trimStr(input).empty()) b.categories = splitByComma(input);

                cout << "New description: ";
                getline(cin, input);
                if (!trimStr(input).empty()) b.description = trimStr(input);

                saveBooks();
                cout << "Book updated successfully.\n";
                return;
            }
        }
        cout << "Book not found.\n";
    }

    void addSummary(int bookId) {
        if (currentUser == nullptr) {
            cout << "Please sign in to submit a summary.\n";
            return;
        }
        cin.ignore();
        string text;
        cout << "Enter your summary: ";
        getline(cin, text);
        text = trimStr(text);
        if (text.empty()) {
            cout << "Summary text cannot be empty.\n";
            return;
        }
        int nextId = summaries.empty() ? 1 : (summaries.back().id + 1);
        summaries.push_back({nextId, bookId, currentUser->username, text});
        cout << "Summary published.\n";
    }

    void editOrDeleteOwnSummary(int summaryId, bool isDelete) {
        if (currentUser == nullptr) {
            cout << "Please sign in first.\n";
            return;
        }
        for (size_t i = 0; i < summaries.size(); ++i) {
            if (summaries[i].id == summaryId) {
                if (summaries[i].authorUsername != currentUser->username && !isAdmin()) {
                    cout << "You can only edit or delete your own summaries.\n";
                    return;
                }
                if (isDelete) {
                    summaries.erase(summaries.begin() + i);
                    cout << "Summary deleted.\n";
                } else {
                    cin.ignore();
                    string newText;
                    cout << "Enter updated summary text: ";
                    getline(cin, newText);
                    if (!trimStr(newText).empty()) {
                        summaries[i].text = trimStr(newText);
                        cout << "Summary updated.\n";
                    }
                }
                return;
            }
        }
        cout << "Summary not found.\n";
    }

    void reportSummary(int summaryId) {
        if (currentUser == nullptr) {
            cout << "Please sign in to submit a report.\n";
            return;
        }
        cin.ignore();
        string reason;
        cout << "Report reason: ";
        getline(cin, reason);
        reason = trimStr(reason);
        if (reason.empty()) {
            cout << "Reason cannot be empty.\n";
            return;
        }
        int nextId = reports.empty() ? 1 : (reports.back().id + 1);
        reports.push_back({nextId, currentUser->username, reason, summaryId, "pending"});
        cout << "Report submitted (status: pending).\n";
    }

    void manageReports() {
        if (!isAdmin()) {
            cout << "Only administrators can review reports.\n";
            return;
        }
        cout << "\n=== Reports Queue ===\n";
        if (reports.empty()) {
            cout << "No reports found.\n";
            return;
        }
        for (auto& r : reports) {
            cout << "[Report #" << r.id << "] By: " << r.reporter
                 << " | Summary #" << r.summaryId
                 << " | Reason: " << r.reason
                 << " | Status: " << r.status << "\n";
        }
        int repId;
        cout << "Enter report ID to update (or 0 to go back): ";
        cin >> repId;
        if (repId == 0) return;

        for (auto& r : reports) {
            if (r.id == repId) {
                int choice;
                cout << "1. reviewed | 2. dismissed | 3. content removed: ";
                cin >> choice;
                if (choice == 1) r.status = "reviewed";
                else if (choice == 2) r.status = "dismissed";
                else if (choice == 3) {
                    r.status = "content removed";
                    summaries.erase(
                        remove_if(summaries.begin(), summaries.end(),
                                  [&](const Summary& s) { return s.id == r.summaryId; }),
                        summaries.end());
                }
                cout << "Report status updated.\n";
                return;
            }
        }
    }

    void viewAllUsersWithPasswords() {
        if (!isAdmin()) {
            cout << "Only administrators can view usernames and passwords.\n";
            return;
        }
        cout << "\n=== Users & Administrators (Admin View) ===\n";
        for (size_t i = 0; i < users.size(); ++i) {
            cout << (i + 1) << ". Username: " << users[i].username
                 << " | Password: " << users[i].password
                 << " | Role: " << users[i].role << "\n";
        }
    }

    void run() {
        while (true) {
            cout << "\n==============================\n";
            cout << "BookShelf System\n";
            if (currentUser == nullptr) {
                cout << "Current Session: GUEST\n";
            } else {
                cout << "Current Session: " << currentUser->username << " [" << currentUser->role << "]\n";
            }
            cout << "==============================\n";
            cout << "1. View Catalog\n";
            cout << "2. View Book Details & Summaries\n";
            cout << "3. Search Books\n";
            cout << "4. Sign In\n";
            cout << "5. Register New Account (USER)\n";
            cout << "6. Sign Out\n";
            cout << "7. Add Summary\n";
            cout << "8. Edit or Delete Summary\n";
            cout << "9. Report Summary\n";

            if (isAdmin()) {
                cout << "--- Admin Controls ---\n";
                cout << "10. Add Book\n";
                cout << "11. Edit Book\n";
                cout << "12. Review Reports & Remove Content\n";
                cout << "13. View All Users & Passwords\n";
            }

            cout << "0. Exit\n";
            cout << "Choice: ";

            int choice;
            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(1000, '\n');
                continue;
            }

            if (choice == 0) {
                break;
            } else if (choice == 1) {
                listBooks();
            } else if (choice == 2) {
                int id;
                cout << "Enter book ID: ";
                cin >> id;
                viewBookDetails(id);
            } else if (choice == 3) {
                cin.ignore();
                string q;
                cout << "Enter title or author keyword: ";
                getline(cin, q);
                searchBooks(q);
            } else if (choice == 4) {
                string u, p;
                cout << "Username: ";
                cin >> u;
                cout << "Password: ";
                cin >> p;
                if (login(u, p)) {
                    cout << "Signed in successfully.\n";
                } else {
                    cout << "Invalid credentials.\n";
                }
            } else if (choice == 5) {
                string u, p;
                cout << "New username: ";
                cin >> u;
                cout << "New password: ";
                cin >> p;
                if (registerUser(u, p)) {
                    cout << "Account created with USER role.\n";
                } else {
                    cout << "Unable to create account (username taken or empty fields).\n";
                }
            } else if (choice == 6) {
                logout();
                cout << "Signed out.\n";
            } else if (choice == 7) {
                int id;
                cout << "Enter book ID: ";
                cin >> id;
                addSummary(id);
            } else if (choice == 8) {
                int sId, act;
                cout << "Enter summary ID: ";
                cin >> sId;
                cout << "1. Edit | 2. Delete: ";
                cin >> act;
                editOrDeleteOwnSummary(sId, act == 2);
            } else if (choice == 9) {
                int sId;
                cout << "Enter summary ID to report: ";
                cin >> sId;
                reportSummary(sId);
            } else if (choice == 10 && isAdmin()) {
                addBook();
            } else if (choice == 11 && isAdmin()) {
                int id;
                cout << "Enter book ID to edit: ";
                cin >> id;
                editBook(id);
            } else if (choice == 12 && isAdmin()) {
                manageReports();
            } else if (choice == 13 && isAdmin()) {
                viewAllUsersWithPasswords();
            } else {
                cout << "Invalid option or insufficient permissions.\n";
            }
        }
    }
};

int main() {
    BookShelfApp app;
    app.run();
    return 0;
}
