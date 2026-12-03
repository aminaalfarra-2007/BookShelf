import java.io.BufferedReader;
import java.io.BufferedWriter;
import java.io.File;
import java.io.FileReader;
import java.io.FileWriter;
import java.io.IOException;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Scanner;

class Book {
    private int id;
    private String title;
    private String author;
    private int year;
    private List<String> categories;
    private String description;

    public Book(int id, String title, String author, int year, List<String> categories, String description) {
        this.id = id;
        this.title = title;
        this.author = author;
        this.year = year;
        this.categories = categories;
        this.description = description;
    }

    public int getId() { return id; }
    public String getTitle() { return title; }
    public void setTitle(String title) { this.title = title; }
    public String getAuthor() { return author; }
    public void setAuthor(String author) { this.author = author; }
    public int getYear() { return year; }
    public void setYear(int year) { this.year = year; }
    public List<String> getCategories() { return categories; }
    public void setCategories(List<String> categories) { this.categories = categories; }
    public String getDescription() { return description; }
    public void setDescription(String description) { this.description = description; }
}

class User {
    private String username;
    private String password;
    private String role; // "ADMIN" or "USER"

    public User(String username, String password, String role) {
        this.username = username;
        this.password = password;
        this.role = role;
    }

    public String getUsername() { return username; }
    public String getPassword() { return password; }
    public String getRole() { return role; }
}

class Summary {
    private int id;
    private int bookId;
    private String authorUsername;
    private String text;

    public Summary(int id, int bookId, String authorUsername, String text) {
        this.id = id;
        this.bookId = bookId;
        this.authorUsername = authorUsername;
        this.text = text;
    }

    public int getId() { return id; }
    public int getBookId() { return bookId; }
    public String getAuthorUsername() { return authorUsername; }
    public String getText() { return text; }
    public void setText(String text) { this.text = text; }
}

class Report {
    private int id;
    private String reporter;
    private String reason;
    private int summaryId;
    private String status; // "pending", "reviewed", "dismissed", "content removed"

    public Report(int id, String reporter, String reason, int summaryId, String status) {
        this.id = id;
        this.reporter = reporter;
        this.reason = reason;
        this.summaryId = summaryId;
        this.status = status;
    }

    public int getId() { return id; }
    public String getReporter() { return reporter; }
    public String getReason() { return reason; }
    public int getSummaryId() { return summaryId; }
    public String getStatus() { return status; }
    public void setStatus(String status) { this.status = status; }
}

public class BookShelfApp {
    private static final String BOOKS_FILE = "books.txt";
    private static final String USERS_FILE = "users.txt";
    private static final String SUMMARIES_FILE = "summaries.txt";
    private static final String REPORTS_FILE = "reports.txt";

    private List<Book> books = new ArrayList<>();
    private List<User> users = new ArrayList<>();
    private List<Summary> summaries = new ArrayList<>();
    private List<Report> reports = new ArrayList<>();
    private User currentUser = null;

    public BookShelfApp() {
        loadUsers();
        ensureDefaultUsers();
        saveUsers();

        loadBooks();
        if (books.isEmpty()) {
            seedDefaultBooks();
            saveBooks();
        }

        loadSummaries();
        loadReports();
    }

    private void ensureDefaultUsers() {
        ensureUser("admin", "admin123", "ADMIN");
        ensureUser("admin2", "admin1234", "ADMIN");
        ensureUser("user", "user123", "USER");
    }

    private void ensureUser(String username, String password, String role) {
        for (User u : users) {
            if (u.getUsername().equalsIgnoreCase(username)) {
                return;
            }
        }
        users.add(new User(username, password, role));
    }

    private void seedDefaultBooks() {
        books.add(new Book(1, "The Alchemist", "Paulo Coelho", 1988,
                Arrays.asList("Fiction", "Philosophy"),
                "A mystical story following Santiago, an Andalusian shepherd boy who yearns to travel in search of a worldly treasure."));
        books.add(new Book(2, "Clean Code", "Robert C. Martin", 2008,
                Arrays.asList("Technology", "Software Engineering"),
                "A practical handbook of agile software craftsmanship, focusing on principles, patterns, and practices of writing readable code."));
        books.add(new Book(3, "1984", "George Orwell", 1949,
                Arrays.asList("Dystopian", "Classics"),
                "A dystopian novel examining the dangers of totalitarianism, mass surveillance, and repressive control."));
        books.add(new Book(4, "Atomic Habits", "James Clear", 2018,
                Arrays.asList("Self-Help", "Psychology"),
                "A comprehensive framework for improving every day through small, incremental changes that compound over time."));
        books.add(new Book(5, "To Kill a Mockingbird", "Harper Lee", 1960,
                Arrays.asList("Fiction", "Classics"),
                "A classic novel set in the American South during the 1930s, exploring themes of racial injustice and human nature."));
    }

    private String sanitizeField(String input) {
        if (input == null) return "";
        return input.replace("|", "/").replace("\r", " ").replace("\n", " ").trim();
    }

    private void loadUsers() {
        users.clear();
        File file = new File(USERS_FILE);
        if (!file.exists()) return;

        try (BufferedReader br = new BufferedReader(new FileReader(file))) {
            String line;
            while ((line = br.readLine()) != null) {
                if (line.trim().isEmpty()) continue;
                String[] parts = line.split("\\|", -1);
                if (parts.length >= 3) {
                    String u = parts[0].trim();
                    String p = parts[1].trim();
                    String r = parts[2].trim().equalsIgnoreCase("ADMIN") ? "ADMIN" : "USER";
                    users.add(new User(u, p, r));
                }
            }
        } catch (IOException e) {
            System.out.println("Error loading users: " + e.getMessage());
        }
    }

    private void saveUsers() {
        try (BufferedWriter bw = new BufferedWriter(new FileWriter(USERS_FILE))) {
            for (User u : users) {
                bw.write(sanitizeField(u.getUsername()) + "|"
                        + sanitizeField(u.getPassword()) + "|"
                        + sanitizeField(u.getRole()));
                bw.newLine();
            }
        } catch (IOException e) {
            System.out.println("Error saving users: " + e.getMessage());
        }
    }

    private void loadBooks() {
        books.clear();
        File file = new File(BOOKS_FILE);
        if (!file.exists()) return;

        try (BufferedReader br = new BufferedReader(new FileReader(file))) {
            String line;
            while ((line = br.readLine()) != null) {
                if (line.trim().isEmpty()) continue;
                String[] parts = line.split("\\|", -1);
                if (parts.length >= 6) {
                    try {
                        int id = Integer.parseInt(parts[0].trim());
                        String title = parts[1].trim();
                        String author = parts[2].trim();
                        int year = Integer.parseInt(parts[3].trim());
                        List<String> cats = new ArrayList<>();
                        for (String c : parts[4].split(",")) {
                            if (!c.trim().isEmpty()) cats.add(c.trim());
                        }
                        String desc = parts[5].trim();
                        books.add(new Book(id, title, author, year, cats, desc));
                    } catch (NumberFormatException ignored) {
                    }
                }
            }
        } catch (IOException e) {
            System.out.println("Error loading books: " + e.getMessage());
        }
    }

    private void saveBooks() {
        try (BufferedWriter bw = new BufferedWriter(new FileWriter(BOOKS_FILE))) {
            for (Book b : books) {
                String catsJoined = String.join(", ", b.getCategories());
                bw.write(b.getId() + "|"
                        + sanitizeField(b.getTitle()) + "|"
                        + sanitizeField(b.getAuthor()) + "|"
                        + b.getYear() + "|"
                        + sanitizeField(catsJoined) + "|"
                        + sanitizeField(b.getDescription()));
                bw.newLine();
            }
        } catch (IOException e) {
            System.out.println("Error saving books: " + e.getMessage());
        }
    }

    private void loadSummaries() {
        summaries.clear();
        File file = new File(SUMMARIES_FILE);
        if (!file.exists()) return;

        try (BufferedReader br = new BufferedReader(new FileReader(file))) {
            String line;
            while ((line = br.readLine()) != null) {
                if (line.trim().isEmpty()) continue;
                String[] parts = line.split("\\|", -1);
                if (parts.length >= 4) {
                    try {
                        int id = Integer.parseInt(parts[0].trim());
                        int bookId = Integer.parseInt(parts[1].trim());
                        String author = parts[2].trim();
                        String text = parts[3].trim();
                        summaries.add(new Summary(id, bookId, author, text));
                    } catch (NumberFormatException ignored) {
                    }
                }
            }
        } catch (IOException e) {
            System.out.println("Error loading summaries: " + e.getMessage());
        }
    }

    private void saveSummaries() {
        try (BufferedWriter bw = new BufferedWriter(new FileWriter(SUMMARIES_FILE))) {
            for (Summary s : summaries) {
                bw.write(s.getId() + "|"
                        + s.getBookId() + "|"
                        + sanitizeField(s.getAuthorUsername()) + "|"
                        + sanitizeField(s.getText()));
                bw.newLine();
            }
        } catch (IOException e) {
            System.out.println("Error saving summaries: " + e.getMessage());
        }
    }

    private void loadReports() {
        reports.clear();
        File file = new File(REPORTS_FILE);
        if (!file.exists()) return;

        try (BufferedReader br = new BufferedReader(new FileReader(file))) {
            String line;
            while ((line = br.readLine()) != null) {
                if (line.trim().isEmpty()) continue;
                String[] parts = line.split("\\|", -1);
                if (parts.length >= 5) {
                    try {
                        int id = Integer.parseInt(parts[0].trim());
                        String reporter = parts[1].trim();
                        String reason = parts[2].trim();
                        int summaryId = Integer.parseInt(parts[3].trim());
                        String status = parts[4].trim();
                        reports.add(new Report(id, reporter, reason, summaryId, status));
                    } catch (NumberFormatException ignored) {
                    }
                }
            }
        } catch (IOException e) {
            System.out.println("Error loading reports: " + e.getMessage());
        }
    }

    private void saveReports() {
        try (BufferedWriter bw = new BufferedWriter(new FileWriter(REPORTS_FILE))) {
            for (Report r : reports) {
                bw.write(r.getId() + "|"
                        + sanitizeField(r.getReporter()) + "|"
                        + sanitizeField(r.getReason()) + "|"
                        + r.getSummaryId() + "|"
                        + sanitizeField(r.getStatus()));
                bw.newLine();
            }
        } catch (IOException e) {
            System.out.println("Error saving reports: " + e.getMessage());
        }
    }

    private int nextBookId() {
        int max = 0;
        for (Book b : books) if (b.getId() > max) max = b.getId();
        return max + 1;
    }

    private int nextSummaryId() {
        int max = 0;
        for (Summary s : summaries) if (s.getId() > max) max = s.getId();
        return max + 1;
    }

    private int nextReportId() {
        int max = 0;
        for (Report r : reports) if (r.getId() > max) max = r.getId();
        return max + 1;
    }

    private Book findBookById(int id) {
        for (Book b : books) if (b.getId() == id) return b;
        return null;
    }

    private Summary findSummaryById(int id) {
        for (Summary s : summaries) if (s.getId() == id) return s;
        return null;
    }

    private Report findReportById(int id) {
        for (Report r : reports) if (r.getId() == id) return r;
        return null;
    }

    public boolean isLoggedIn() {
        return currentUser != null;
    }

    public boolean isAdmin() {
        return currentUser != null && "ADMIN".equalsIgnoreCase(currentUser.getRole());
    }

    public boolean login(String username, String password) {
        for (User u : users) {
            if (u.getUsername().equals(username) && u.getPassword().equals(password)) {
                currentUser = u;
                return true;
            }
        }
        return false;
    }

    public boolean registerUser(String username, String password) {
        String cleanU = username == null ? "" : username.trim();
        String cleanP = password == null ? "" : password.trim();
        if (cleanU.isEmpty() || cleanP.isEmpty() || cleanU.contains("|") || cleanP.contains("|")) {
            return false;
        }
        for (User u : users) {
            if (u.getUsername().equalsIgnoreCase(cleanU)) {
                return false;
            }
        }
        User created = new User(cleanU, cleanP, "USER");
        users.add(created);
        saveUsers();
        currentUser = created;
        return true;
    }

    public void logout() {
        currentUser = null;
    }

    public void listBooks() {
        System.out.println("\n=== Book Catalog ===");
        if (books.isEmpty()) {
            System.out.println("No books available.");
            return;
        }
        for (Book b : books) {
            System.out.println("ID: " + b.getId()
                    + " | Title: " + b.getTitle()
                    + " | Author: " + b.getAuthor()
                    + " | Year: " + b.getYear()
                    + " | Categories: " + String.join(", ", b.getCategories()));
            System.out.println("   Description: " + b.getDescription());
        }
    }

    public void searchBooks(String query) {
        String q = query == null ? "" : query.trim().toLowerCase();
        System.out.println("\n=== Search Results ===");
        boolean found = false;
        for (Book b : books) {
            String cats = String.join(", ", b.getCategories()).toLowerCase();
            if (b.getTitle().toLowerCase().contains(q)
                    || b.getAuthor().toLowerCase().contains(q)
                    || cats.contains(q)) {
                System.out.println("[" + b.getId() + "] " + b.getTitle()
                        + " by " + b.getAuthor() + " (" + b.getYear() + ")");
                found = true;
            }
        }
        if (!found) {
            System.out.println("No matching books found.");
        }
    }

    public void addBook(Scanner sc) {
        if (!isAdmin()) {
            System.out.println("Access denied. Admin privileges required.");
            return;
        }
        System.out.print("Title: ");
        String title = sc.nextLine().trim();
        System.out.print("Author: ");
        String author = sc.nextLine().trim();
        System.out.print("Year: ");
        int year = readInt(sc, -1);
        System.out.print("Categories (comma-separated): ");
        String catsRaw = sc.nextLine().trim();
        System.out.print("Description: ");
        String desc = sc.nextLine().trim();

        if (title.isEmpty() || author.isEmpty() || year <= 0) {
            System.out.println("Invalid book details.");
            return;
        }

        List<String> cats = new ArrayList<>();
        for (String c : catsRaw.split(",")) {
            if (!c.trim().isEmpty()) cats.add(c.trim());
        }
        if (cats.isEmpty()) cats.add("General");

        Book b = new Book(nextBookId(), title, author, year, cats, desc);
        books.add(b);
        saveBooks();
        System.out.println("Book added with ID: " + b.getId());
    }

    public void editBook(Scanner sc) {
        if (!isAdmin()) {
            System.out.println("Access denied. Admin privileges required.");
            return;
        }
        System.out.print("Enter Book ID to edit: ");
        int id = readInt(sc, -1);
        Book b = findBookById(id);
        if (b == null) {
            System.out.println("Book not found.");
            return;
        }
        System.out.print("New Title (current: " + b.getTitle() + ", blank to keep): ");
        String title = sc.nextLine().trim();
        if (!title.isEmpty()) b.setTitle(title);

        System.out.print("New Author (current: " + b.getAuthor() + ", blank to keep): ");
        String author = sc.nextLine().trim();
        if (!author.isEmpty()) b.setAuthor(author);

        System.out.print("New Year (current: " + b.getYear() + ", 0 to keep): ");
        int year = readInt(sc, 0);
        if (year > 0) b.setYear(year);

        System.out.print("New Categories (comma-separated, blank to keep): ");
        String catsRaw = sc.nextLine().trim();
        if (!catsRaw.isEmpty()) {
            List<String> cats = new ArrayList<>();
            for (String c : catsRaw.split(",")) {
                if (!c.trim().isEmpty()) cats.add(c.trim());
            }
            if (!cats.isEmpty()) b.setCategories(cats);
        }

        System.out.print("New Description (blank to keep): ");
        String desc = sc.nextLine().trim();
        if (!desc.isEmpty()) b.setDescription(desc);

        saveBooks();
        System.out.println("Book updated.");
    }

    public void deleteBook(Scanner sc) {
        if (!isAdmin()) {
            System.out.println("Access denied. Admin privileges required.");
            return;
        }
        System.out.print("Enter Book ID to delete: ");
        int id = readInt(sc, -1);
        Book b = findBookById(id);
        if (b == null) {
            System.out.println("Book not found.");
            return;
        }
        books.remove(b);
        summaries.removeIf(s -> s.getBookId() == id);
        saveBooks();
        saveSummaries();
        System.out.println("Book and its summaries deleted.");
    }

    public void listSummaries() {
        System.out.println("\n=== Book Summaries ===");
        if (summaries.isEmpty()) {
            System.out.println("No summaries available.");
            return;
        }
        for (Summary s : summaries) {
            Book b = findBookById(s.getBookId());
            String bookTitle = b != null ? b.getTitle() : ("Book#" + s.getBookId());
            System.out.println("Summary ID: " + s.getId()
                    + " | Book: " + bookTitle + " (ID " + s.getBookId() + ")"
                    + " | Author: " + s.getAuthorUsername());
            System.out.println("   " + s.getText());
        }
    }

    public void addSummary(Scanner sc) {
        if (!isLoggedIn()) {
            System.out.println("Please sign in to add a summary.");
            return;
        }
        System.out.print("Book ID: ");
        int bookId = readInt(sc, -1);
        if (findBookById(bookId) == null) {
            System.out.println("Book not found.");
            return;
        }
        System.out.print("Summary text: ");
        String text = sc.nextLine().trim();
        if (text.isEmpty()) {
            System.out.println("Summary cannot be empty.");
            return;
        }
        Summary s = new Summary(nextSummaryId(), bookId, currentUser.getUsername(), text);
        summaries.add(s);
        saveSummaries();
        System.out.println("Summary added with ID: " + s.getId());
    }

    public void editSummary(Scanner sc) {
        if (!isLoggedIn()) {
            System.out.println("Please sign in first.");
            return;
        }
        System.out.print("Summary ID to edit: ");
        int id = readInt(sc, -1);
        Summary s = findSummaryById(id);
        if (s == null) {
            System.out.println("Summary not found.");
            return;
        }
        if (!s.getAuthorUsername().equals(currentUser.getUsername()) && !isAdmin()) {
            System.out.println("You can only edit your own summaries.");
            return;
        }
        System.out.print("New summary text: ");
        String text = sc.nextLine().trim();
        if (text.isEmpty()) {
            System.out.println("Summary text cannot be empty.");
            return;
        }
        s.setText(text);
        saveSummaries();
        System.out.println("Summary updated.");
    }

    public void deleteSummary(Scanner sc) {
        if (!isLoggedIn()) {
            System.out.println("Please sign in first.");
            return;
        }
        System.out.print("Summary ID to delete: ");
        int id = readInt(sc, -1);
        Summary s = findSummaryById(id);
        if (s == null) {
            System.out.println("Summary not found.");
            return;
        }
        if (!s.getAuthorUsername().equals(currentUser.getUsername()) && !isAdmin()) {
            System.out.println("You can only delete your own summaries.");
            return;
        }
        summaries.remove(s);
        saveSummaries();
        System.out.println("Summary deleted.");
    }

    public void reportSummary(Scanner sc) {
        if (!isLoggedIn()) {
            System.out.println("Please sign in to submit a report.");
            return;
        }
        System.out.print("Summary ID to report: ");
        int summaryId = readInt(sc, -1);
        if (findSummaryById(summaryId) == null) {
            System.out.println("Summary not found.");
            return;
        }
        System.out.print("Reason for report: ");
        String reason = sc.nextLine().trim();
        if (reason.isEmpty()) {
            System.out.println("Reason cannot be empty.");
            return;
        }
        Report r = new Report(nextReportId(), currentUser.getUsername(), reason, summaryId, "pending");
        reports.add(r);
        saveReports();
        System.out.println("Report submitted with ID: " + r.getId() + " (status: pending)");
    }

    public void manageReports(Scanner sc) {
        if (!isAdmin()) {
            System.out.println("Access denied. Admin privileges required.");
            return;
        }
        System.out.println("\n=== Moderation Reports ===");
        if (reports.isEmpty()) {
            System.out.println("No reports found.");
            return;
        }
        for (Report r : reports) {
            System.out.println("Report ID: " + r.getId()
                    + " | Summary ID: " + r.getSummaryId()
                    + " | Reporter: " + r.getReporter()
                    + " | Status: " + r.getStatus()
                    + " | Reason: " + r.getReason());
        }
        System.out.print("Enter Report ID to update (0 to cancel): ");
        int reportId = readInt(sc, 0);
        if (reportId == 0) return;

        Report target = findReportById(reportId);
        if (target == null) {
            System.out.println("Report not found.");
            return;
        }
        System.out.println("Select status: 1) reviewed  2) dismissed  3) content removed");
        int opt = readInt(sc, 0);
        if (opt == 1) {
            target.setStatus("reviewed");
        } else if (opt == 2) {
            target.setStatus("dismissed");
        } else if (opt == 3) {
            target.setStatus("content removed");
            summaries.removeIf(s -> s.getId() == target.getSummaryId());
            saveSummaries();
        } else {
            System.out.println("Invalid status option.");
            return;
        }
        saveReports();
        System.out.println("Report status updated to: " + target.getStatus());
    }

    public void viewAllUsersWithPasswords() {
        if (!isAdmin()) {
            System.out.println("Access denied. Admin privileges required.");
            return;
        }
        System.out.println("\n=== Registered Users & Credentials (Admin View) ===");
        for (int i = 0; i < users.size(); i++) {
            User u = users.get(i);
            System.out.println((i + 1) + ". Username: " + u.getUsername()
                    + " | Password: " + u.getPassword()
                    + " | Role: " + u.getRole());
        }
    }

    private int readInt(Scanner sc, int fallback) {
        String raw = sc.nextLine().trim();
        try {
            return Integer.parseInt(raw);
        } catch (NumberFormatException e) {
            return fallback;
        }
    }

    public void run() {
        Scanner sc = new Scanner(System.in);
        while (true) {
            String roleLabel = currentUser == null ? "GUEST" : (currentUser.getUsername() + " [" + currentUser.getRole() + "]");
            System.out.println("\n================ BookShelf (Java) ================");
            System.out.println("Current Session: " + roleLabel);
            System.out.println("1. List Books");
            System.out.println("2. Search Books");
            System.out.println("3. View Summaries");
            System.out.println("4. Sign In");
            System.out.println("5. Register Account (USER)");
            System.out.println("6. Sign Out");
            if (isLoggedIn()) {
                System.out.println("7. Add Summary");
                System.out.println("8. Edit Summary");
                System.out.println("9. Delete Summary");
                System.out.println("10. Report Summary");
            }
            if (isAdmin()) {
                System.out.println("--- Admin Actions ---");
                System.out.println("11. Add Book");
                System.out.println("12. Edit Book");
                System.out.println("13. Delete Book");
                System.out.println("14. Manage Reports");
                System.out.println("15. View Users & Passwords");
            }
            System.out.println("0. Exit");
            System.out.print("Choice: ");

            int choice = readInt(sc, -1);
            switch (choice) {
                case 0:
                    System.out.println("Exiting BookShelf...");
                    sc.close();
                    return;
                case 1:
                    listBooks();
                    break;
                case 2:
                    System.out.print("Search query (title, author, category): ");
                    searchBooks(sc.nextLine());
                    break;
                case 3:
                    listSummaries();
                    break;
                case 4:
                    System.out.print("Username: ");
                    String lu = sc.nextLine();
                    System.out.print("Password: ");
                    String lp = sc.nextLine();
                    System.out.println(login(lu, lp) ? "Signed in successfully." : "Invalid username or password.");
                    break;
                case 5:
                    System.out.print("New username: ");
                    String ru = sc.nextLine();
                    System.out.print("New password: ");
                    String rp = sc.nextLine();
                    System.out.println(registerUser(ru, rp)
                            ? "Account created with default role: USER."
                            : "Registration failed (username taken or invalid input).");
                    break;
                case 6:
                    logout();
                    System.out.println("Signed out.");
                    break;
                case 7:
                    addSummary(sc);
                    break;
                case 8:
                    editSummary(sc);
                    break;
                case 9:
                    deleteSummary(sc);
                    break;
                case 10:
                    reportSummary(sc);
                    break;
                case 11:
                    addBook(sc);
                    break;
                case 12:
                    editBook(sc);
                    break;
                case 13:
                    deleteBook(sc);
                    break;
                case 14:
                    manageReports(sc);
                    break;
                case 15:
                    viewAllUsersWithPasswords();
                    break;
                default:
                    System.out.println("Invalid choice.");
                    break;
            }
        }
    }

    public static void main(String[] args) {
        BookShelfApp app = new BookShelfApp();
        app.run();
    }
}