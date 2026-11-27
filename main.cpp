#include <windows.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cstdlib>
#include <stdexcept>
#include <limits>

using namespace std;

// ألوان بسيطة ومرتبة لويندوز Console
namespace Color {
    inline void set(int code) {
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), code);
    }
    const int RESET   = 7;
    const int CYAN    = 11;
    const int GREEN   = 10;
    const int YELLOW  = 14;
    const int RED     = 12;
    const int MAGENTA = 13;
}

void pauseScreen() {
    Color::set(Color::YELLOW);
    cout << "\nاضغطي Enter للعودة للقائمة...";
    Color::set(Color::RESET);
    cin.get();
}

void clearScreen() {
    system("cls");
    system("chcp 65001 > nul");
}

// ==================== 1. MODELS ====================
struct Book {
    int id;
    string title;
    string author;
    int year;
    string description;
    string coverRef;
};

struct User {
    string username;
    string password;
    string role; // "ADMIN" أو "USER"
};

// ==================== 2. DATA LAYER ====================
class BookRepository {
private:
    string filePath;

public:
    BookRepository(const string& path = "books.txt") : filePath(path) {}

    void addBook(const Book& book) {
        ofstream out(filePath, ios::app);
        if (!out.is_open()) {
            throw runtime_error("تعذر فتح ملف الكتب للكتابة.");
        }
        out << book.id << "|"
            << book.title << "|"
            << book.author << "|"
            << book.year << "|"
            << book.description << "|"
            << book.coverRef << "\n";
        out.close();
    }

    vector<Book> getAllBooks() {
        vector<Book> books;
        ifstream in(filePath);
        if (!in.is_open()) return books;

        string line;
        while (getline(in, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string idStr, title, author, yearStr, desc, cover;

            if (getline(ss, idStr, '|') &&
                getline(ss, title, '|') &&
                getline(ss, author, '|') &&
                getline(ss, yearStr, '|') &&
                getline(ss, desc, '|') &&
                getline(ss, cover)) {
                Book b;
                b.id = stoi(idStr);
                b.title = title;
                b.author = author;
                b.year = stoi(yearStr);
                b.description = desc;
                b.coverRef = cover;
                books.push_back(b);
            }
        }
        in.close();
        return books;
    }

    Book* getBookById(int id, vector<Book>& books) {
        for (auto& b : books) {
            if (b.id == id) return &b;
        }
        return nullptr;
    }
};

class UserRepository {
private:
    string filePath;

public:
    UserRepository(const string& path = "users.txt") : filePath(path) {}

    void addUser(const User& user) {
        ofstream out(filePath, ios::app);
        if (!out.is_open()) {
            throw runtime_error("تعذر فتح ملف المستخدمين للكتابة.");
        }
        out << user.username << "|" << user.password << "|" << user.role << "\n";
        out.close();
    }

    vector<User> getAllUsers() {
        vector<User> users;
        ifstream in(filePath);
        if (!in.is_open()) return users;

        string line;
        while (getline(in, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string uname, pass, role;

            if (getline(ss, uname, '|') &&
                getline(ss, pass, '|') &&
                getline(ss, role)) {
                users.push_back({uname, pass, role});
            }
        }
        in.close();
        return users;
    }
};

// ==================== 3. APPLICATION LAYER ====================
class AuthService {
private:
    UserRepository& repo;
    User* currentUser = nullptr;

public:
    AuthService(UserRepository& r) : repo(r) {}

    ~AuthService() {
        logout();
    }

    bool registerUser(const string& username, const string& password, const string& role = "USER") {
        if (username.empty() || password.empty()) {
            throw invalid_argument("اسم المستخدم وكلمة المرور مطلوبة.");
        }
        vector<User> users = repo.getAllUsers();
        for (const auto& u : users) {
            if (u.username == username) {
                return false;
            }
        }
        repo.addUser({username, password, role});
        return true;
    }

    bool login(const string& username, const string& password) {
        vector<User> users = repo.getAllUsers();
        for (auto& u : users) {
            if (u.username == username && u.password == password) {
                logout();
                currentUser = new User(u);
                return true;
            }
        }
        return false;
    }

    void logout() {
        if (currentUser != nullptr) {
            delete currentUser;
            currentUser = nullptr;
        }
    }

    User* getCurrentUser() const { return currentUser; }
    bool isLoggedIn() const { return currentUser != nullptr; }
    bool isAdmin() const { return currentUser != nullptr && currentUser->role == "ADMIN"; }
};

class BookService {
private:
    BookRepository& repo;

public:
    BookService(BookRepository& r) : repo(r) {}

    void addBook(const string& title, const string& author, int year,
                 const string& description, const string& coverRef) {
        if (title.empty() || author.empty()) {
            throw invalid_argument("عنوان الكتاب واسم المؤلف مطلوبان.");
        }
        if (year < 0 || year > 2100) {
            throw invalid_argument("سنة النشر غير صالحة.");
        }

        vector<Book> current = repo.getAllBooks();
        int nextId = (int)current.size() + 1;

        Book b{nextId, title, author, year, description, coverRef};
        repo.addBook(b);
    }

    vector<Book> listBooks() { return repo.getAllBooks(); }

    Book* viewBookDetails(int id, vector<Book>& books) {
        return repo.getBookById(id, books);
    }

    vector<Book> searchBooks(const string& query) {
        vector<Book> all = repo.getAllBooks();
        vector<Book> results;
        if (query.empty()) return results;

        for (const auto& b : all) {
            if (b.title.find(query) != string::npos || b.author.find(query) != string::npos) {
                results.push_back(b);
            }
        }
        return results;
    }
};

class ReportService {
private:
    BookRepository& bookRepo;
    UserRepository& userRepo;

public:
    ReportService(BookRepository& br, UserRepository& ur) : bookRepo(br), userRepo(ur) {}

    void generateSummaryReport() {
        vector<Book> books = bookRepo.getAllBooks();
        vector<User> users = userRepo.getAllUsers();

        int adminCount = 0;
        int regularUserCount = 0;
        for (const auto& u : users) {
            if (u.role == "ADMIN") adminCount++;
            else regularUserCount++;
        }

        Color::set(Color::MAGENTA);
        cout << "\n+------------------------------------------+\n";
        cout << "|        تقرير إحصائيات نظام BookShelf      |\n";
        cout << "+------------------------------------------+\n";
        Color::set(Color::RESET);

        cout << "إجمالي الكتب المسجلة : " << books.size() << "\n";
        cout << "إجمالي الحسابات      : " << users.size() << "\n";
        cout << " - المسؤولون (ADMIN) : " << adminCount << "\n";
        cout << " - المستخدمون (USER) : " << regularUserCount << "\n";

        if (!books.empty()) {
            const auto& lastBook = books.back();
            cout << "أحدث كتاب مضاف       : [" << lastBook.title << "] - " << lastBook.author << "\n";
        }
        Color::set(Color::MAGENTA);
        cout << "+------------------------------------------+\n";
        Color::set(Color::RESET);
    }
};

// ==================== 4. PRESENTATION LAYER ====================
int main() {
    system("chcp 65001 > nul");

    BookRepository bookRepo("books.txt");
    BookService bookService(bookRepo);

    UserRepository userRepo("users.txt");
    AuthService authService(userRepo);

    ReportService reportService(bookRepo, userRepo);

    if (userRepo.getAllUsers().empty()) {
        authService.registerUser("admin", "admin123", "ADMIN");
        authService.registerUser("user", "user123", "USER");
    }

    int choice = -1;

    while (choice != 0) {
        clearScreen();

        Color::set(Color::CYAN);
        cout << "+==========================================+\n";
        cout << "|         نظام مكتبة الكتب (BookShelf)      |\n";
        cout << "+==========================================+\n";
        Color::set(Color::RESET);

        if (authService.isLoggedIn()) {
            User* u = authService.getCurrentUser();
            Color::set(Color::GREEN);
            cout << "المستخدم: " << u->username << "  |  الصلاحية: " << u->role << "\n";
            Color::set(Color::RESET);
        } else {
            Color::set(Color::YELLOW);
            cout << "الحالة: زائر (غير مسجّل دخول)\n";
            Color::set(Color::RESET);
        }

        cout << "--------------------------------------------\n";
        cout << "  1. عرض جميع الكتب\n";
        cout << "  2. عرض تفاصيل كتاب برقم الـ ID\n";
        cout << "  3. البحث عن كتاب (عنوان / مؤلف)\n";

        if (authService.isAdmin()) {
            Color::set(Color::MAGENTA);
            cout << "  4. [ADMIN] إضافة كتاب جديد\n";
            cout << "  7. [ADMIN] عرض تقرير النظام والإحصائيات\n";
            Color::set(Color::RESET);
        }

        if (!authService.isLoggedIn()) {
            cout << "  5. تسجيل الدخول (Login)\n";
            cout << "  6. إنشاء حساب جديد (Register)\n";
        } else {
            cout << "  5. تسجيل الخروج (Logout)\n";
        }

        Color::set(Color::RED);
        cout << "  0. خروج\n";
        Color::set(Color::RESET);
        cout << "--------------------------------------------\n";
        cout << "اختاري رقم الخيار: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            Color::set(Color::RED);
            cout << "إدخال غير صحيح!\n";
            Color::set(Color::RESET);
            pauseScreen();
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        try {
            if (choice == 1) {
                vector<Book> books = bookService.listBooks();
                Color::set(Color::CYAN);
                cout << "\n=== جميع الكتب (" << books.size() << ") ===\n";
                Color::set(Color::RESET);
                if (books.empty()) {
                    cout << "لا توجد كتب مسجلة حالياً.\n";
                } else {
                    for (const auto& b : books) {
                        cout << "  [" << b.id << "] " << b.title << " — " << b.author << " (" << b.year << ")\n";
                    }
                }
                pauseScreen();
            }
            else if (choice == 2) {
                vector<Book> books = bookService.listBooks();
                int chosenId;
                cout << "\nأدخلي رقم الـ ID للكتاب: ";
                cin >> chosenId;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                Book* details = bookService.viewBookDetails(chosenId, books);
                if (details != nullptr) {
                    Color::set(Color::GREEN);
                    cout << "\n=== تفاصيل الكتاب ===\n";
                    Color::set(Color::RESET);
                    cout << "  الرقم  : " << details->id << "\n";
                    cout << "  العنوان: " << details->title << "\n";
                    cout << "  المؤلف : " << details->author << "\n";
                    cout << "  السنة  : " << details->year << "\n";
                    cout << "  الغلاف : " << details->coverRef << "\n";
                    cout << "  الوصف : " << details->description << "\n";
                } else {
                    Color::set(Color::RED);
                    cout << "لم يتم العثور على كتاب بهذا الرقم.\n";
                    Color::set(Color::RESET);
                }
                pauseScreen();
            }
            else if (choice == 3) {
                string query;
                cout << "\nأدخلي كلمة للبحث: ";
                getline(cin, query);

                vector<Book> results = bookService.searchBooks(query);
                Color::set(Color::CYAN);
                cout << "\n=== نتائج البحث (" << results.size() << ") ===\n";
                Color::set(Color::RESET);
                if (results.empty()) {
                    cout << "لا توجد نتائج مطابقة.\n";
                } else {
                    for (const auto& b : results) {
                        cout << "  [" << b.id << "] " << b.title << " — " << b.author << "\n";
                    }
                }
                pauseScreen();
            }
            else if (choice == 4) {
                if (!authService.isAdmin()) {
                    Color::set(Color::RED);
                    cout << "هذه الخاصية مخصصة للـ ADMIN فقط!\n";
                    Color::set(Color::RESET);
                    pauseScreen();
                    continue;
                }
                string title, author, description, coverRef;
                int year;

                cout << "\n=== إضافة كتاب جديد ===\n";
                cout << "العنوان: ";
                getline(cin, title);
                cout << "المؤلف: ";
                getline(cin, author);
                cout << "سنة النشر: ";
                cin >> year;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "الوصف: ";
                getline(cin, description);
                cout << "مسار الغلاف: ";
                getline(cin, coverRef);

                bookService.addBook(title, author, year, description, coverRef);
                Color::set(Color::GREEN);
                cout << "تمت إضافة الكتاب بنجاح!\n";
                Color::set(Color::RESET);
                pauseScreen();
            }
            else if (choice == 5) {
                if (authService.isLoggedIn()) {
                    authService.logout();
                    Color::set(Color::YELLOW);
                    cout << "تم تسجيل الخروج.\n";
                    Color::set(Color::RESET);
                } else {
                    string u, p;
                    cout << "\n=== تسجيل الدخول ===\n";
                    cout << "اسم المستخدم: ";
                    getline(cin, u);
                    cout << "كلمة المرور: ";
                    getline(cin, p);

                    if (authService.login(u, p)) {
                        Color::set(Color::GREEN);
                        cout << "أهلاً بكِ " << u << "!\n";
                        Color::set(Color::RESET);
                    } else {
                        Color::set(Color::RED);
                        cout << "بيانات الدخول غير صحيحة.\n";
                        Color::set(Color::RESET);
                    }
                }
                pauseScreen();
            }
            else if (choice == 6 && !authService.isLoggedIn()) {
                string u, p;
                cout << "\n=== إنشاء حساب جديد ===\n";
                cout << "اسم المستخدم: ";
                getline(cin, u);
                cout << "كلمة المرور: ";
                getline(cin, p);

                if (authService.registerUser(u, p, "USER")) {
                    Color::set(Color::GREEN);
                    cout << "تم إنشاء الحساب بنجاح!\n";
                    Color::set(Color::RESET);
                } else {
                    Color::set(Color::RED);
                    cout << "اسم المستخدم موجود مسبقاً.\n";
                    Color::set(Color::RESET);
                }
                pauseScreen();
            }
            else if (choice == 7) {
                if (!authService.isAdmin()) {
                    Color::set(Color::RED);
                    cout << "التقارير مخصصة للـ ADMIN فقط!\n";
                    Color::set(Color::RESET);
                    pauseScreen();
                    continue;
                }
                reportService.generateSummaryReport();
                pauseScreen();
            }
            else if (choice == 0) {
                Color::set(Color::CYAN);
                cout << "\nيعطيكِ العافية، إلى اللقاء!\n";
                Color::set(Color::RESET);
            }
            else {
                Color::set(Color::RED);
                cout << "خيار غير موجود.\n";
                Color::set(Color::RESET);
                pauseScreen();
            }
        } catch (const exception& e) {
            Color::set(Color::RED);
            cerr << "خطأ: " << e.what() << "\n";
            Color::set(Color::RESET);
            pauseScreen();
        }
    }

    return 0;
}