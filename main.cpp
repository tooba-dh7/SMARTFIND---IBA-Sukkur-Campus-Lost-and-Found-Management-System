#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <limits>
#include <iomanip>
using namespace std;

const int MAX_USERS = 200;
const int MAX_ITEMS = 500;
const int MAX_CLAIMS = 500;

struct User {
    int id;
    string name, cms, password, role;
};

struct Item {
    int id;
    int reporterId;
    string type, name, category, color, description;
    string location, date, contact, status;
};

struct Claim {
    int id;
    int itemId;
    int claimantId;
    string reason;
    string status;
};

User users[MAX_USERS];
Item items[MAX_ITEMS];
Claim claims[MAX_CLAIMS];

int userCount = 0, itemCount = 0, claimCount = 0;
int nextUserId = 1001, nextItemId = 2001, nextClaimId = 3001;

const string USERS_FILE = "smartfind_users.txt";
const string ITEMS_FILE = "smartfind_items.txt";
const string CLAIMS_FILE = "smartfind_claims.txt";

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

string readLine(const string &prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    return value;
}

int readInt(const string &prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            clearInput();
            return value;
        }
        cout << "Please enter a valid number.\n";
        clearInput();
    }
}

void pauseScreen() {
    cout << "\nPress Enter to continue...";
    cin.get();
}

string cleanField(string value) {
    for (int i = 0; i < (int)value.length(); i++) {
        if (value[i] == '|') value[i] = '/';
    }
    return value;
}

void loadUsers() {
    ifstream file(USERS_FILE.c_str());
    string line;
    while (getline(file, line) && userCount < MAX_USERS) {
        stringstream ss(line);
        string id;
        User u;
        if (getline(ss, id, '|') &&
            getline(ss, u.name, '|') &&
            getline(ss, u.cms, '|') &&
            getline(ss, u.password, '|') &&
            getline(ss, u.role, '|')) {
            u.id = atoi(id.c_str());
            users[userCount++] = u;
            if (u.id >= nextUserId) nextUserId = u.id + 1;
        }
    }
}

void loadItems() {
    ifstream file(ITEMS_FILE.c_str());
    string line;
    while (getline(file, line) && itemCount < MAX_ITEMS) {
        stringstream ss(line);
        string id, reporter;
        Item item;
        if (getline(ss, id, '|') &&
            getline(ss, reporter, '|') &&
            getline(ss, item.type, '|') &&
            getline(ss, item.name, '|') &&
            getline(ss, item.category, '|') &&
            getline(ss, item.color, '|') &&
            getline(ss, item.description, '|') &&
            getline(ss, item.location, '|') &&
            getline(ss, item.date, '|') &&
            getline(ss, item.contact, '|') &&
            getline(ss, item.status, '|')) {
            item.id = atoi(id.c_str());
            item.reporterId = atoi(reporter.c_str());
            items[itemCount++] = item;
            if (item.id >= nextItemId) nextItemId = item.id + 1;
        }
    }
}

void loadClaims() {
    ifstream file(CLAIMS_FILE.c_str());
    string line;
    while (getline(file, line) && claimCount < MAX_CLAIMS) {
        stringstream ss(line);
        string id, item, claimant;
        Claim c;
        if (getline(ss, id, '|') &&
            getline(ss, item, '|') &&
            getline(ss, claimant, '|') &&
            getline(ss, c.reason, '|') &&
            getline(ss, c.status, '|')) {
            c.id = atoi(id.c_str());
            c.itemId = atoi(item.c_str());
            c.claimantId = atoi(claimant.c_str());
            claims[claimCount++] = c;
            if (c.id >= nextClaimId) nextClaimId = c.id + 1;
        }
    }
}

void saveUsers() {
    ofstream file(USERS_FILE.c_str());
    for (int i = 0; i < userCount; i++) {
        file << users[i].id << "|" << cleanField(users[i].name) << "|"
             << cleanField(users[i].cms) << "|" << cleanField(users[i].password)
             << "|" << users[i].role << "\n";
    }
}

void saveItems() {
    ofstream file(ITEMS_FILE.c_str());
    for (int i = 0; i < itemCount; i++) {
        Item x = items[i];
        file << x.id << "|" << x.reporterId << "|" << x.type << "|"
             << cleanField(x.name) << "|" << cleanField(x.category) << "|"
             << cleanField(x.color) << "|" << cleanField(x.description) << "|"
             << cleanField(x.location) << "|" << cleanField(x.date) << "|"
             << cleanField(x.contact) << "|" << x.status << "\n";
    }
}

void saveClaims() {
    ofstream file(CLAIMS_FILE.c_str());
    for (int i = 0; i < claimCount; i++) {
        file << claims[i].id << "|" << claims[i].itemId << "|"
             << claims[i].claimantId << "|" << cleanField(claims[i].reason)
             << "|" << claims[i].status << "\n";
    }
}

void saveAll() {
    saveUsers();
    saveItems();
    saveClaims();
}

int findUserIndex(int id) {
    for (int i = 0; i < userCount; i++)
        if (users[i].id == id) return i;
    return -1;
}

int findItemIndex(int id) {
    for (int i = 0; i < itemCount; i++)
        if (items[i].id == id) return i;
    return -1;
}

int findClaimIndex(int id) {
    for (int i = 0; i < claimCount; i++)
        if (claims[i].id == id) return i;
    return -1;
}

string userName(int id) {
    int index = findUserIndex(id);
    if (index == -1) return "Unknown user";
    return users[index].name;
}

void heading() {
    cout << "\n============================================================\n";
    cout << "                 SMARTFIND - SUKKUR IBA\n";
    cout << "             Campus Lost & Found Management\n";
    cout << "============================================================\n";
}

void displayItem(const Item &x) {
    cout << "\n------------------------------------------------------------\n";
    cout << "Item ID       : " << x.id << "\n";
    cout << "Report Type   : " << (x.type == "LOST" ? "LOST ITEM" : "FOUND ITEM") << "\n";
    cout << "Item Name     : " << x.name << "\n";
    cout << "Category      : " << x.category << "\n";
    cout << "Color         : " << x.color << "\n";
    cout << "Description   : " << x.description << "\n";
    cout << "Location      : " << x.location << "\n";
    cout << "Date          : " << x.date << "\n";
    cout << "Contact       : " << x.contact << "\n";
    cout << "Reported By   : " << userName(x.reporterId) << "\n";
    cout << "Status        : " << x.status << "\n";
    cout << "------------------------------------------------------------\n";
}

void displayClaim(const Claim &c) {
    cout << "\nClaim ID: " << c.id
         << " | Item ID: " << c.itemId
         << " | Claimant: " << userName(c.claimantId)
         << " | Status: " << c.status << "\n";
    cout << "Reason: " << c.reason << "\n";
}

int login() {
    heading();
    cout << "1. Student Login\n";
    cout << "2. Admin Login\n";
    cout << "0. Back\n";
    int choice = readInt("\nChoose: ");
    if (choice == 0) return -1;

    string cms = readLine("CMS ID / Admin username: ");
    string password = readLine("Password: ");

    for (int i = 0; i < userCount; i++) {
        if (users[i].cms == cms && users[i].password == password) {
            if (choice == 1 && users[i].role == "STUDENT") return users[i].id;
            if (choice == 2 && users[i].role == "ADMIN") return users[i].id;
        }
    }
    cout << "\nInvalid login details or account type.\n";
    pauseScreen();
    return -1;
}

void registerStudent() {
    heading();
    if (userCount >= MAX_USERS) {
        cout << "User storage is full.\n";
        pauseScreen();
        return;
    }

    User u;
    cout << "                 STUDENT REGISTRATION\n\n";
    u.name = readLine("Full name: ");
    u.cms = readLine("Sukkur IBA CMS ID: ");

    for (int i = 0; i < userCount; i++) {
        if (users[i].cms == u.cms) {
            cout << "An account with this CMS ID already exists.\n";
            pauseScreen();
            return;
        }
    }

    u.password = readLine("Create password: ");
    if (u.name.empty() || u.cms.empty() || u.password.empty()) {
        cout << "All fields are required.\n";
        pauseScreen();
        return;
    }

    u.id = nextUserId++;
    u.role = "STUDENT";
    users[userCount++] = u;
    saveUsers();

    cout << "\nRegistration successful. Your user ID is " << u.id << ".\n";
    cout << "You can now log in using your CMS ID and password.\n";
    pauseScreen();
}

void reportItem(int currentUser, const string &type) {
    heading();
    if (itemCount >= MAX_ITEMS) {
        cout << "Item storage is full.\n";
        pauseScreen();
        return;
    }

    Item x;
    x.id = nextItemId++;
    x.reporterId = currentUser;
    x.type = type;
    cout << (type == "LOST" ? "                 REPORT A LOST ITEM\n\n" : "                 REPORT A FOUND ITEM\n\n");
    x.name = readLine("Item name: ");
    x.category = readLine("Category: ");
    x.color = readLine("Color: ");
    x.description = readLine("Description / identifying details: ");
    x.location = readLine("Location (e.g. library, cafeteria, lab): ");
    x.date = readLine("Date (DD-MM-YYYY): ");
    x.contact = readLine("Contact information: ");

    if (x.name.empty() || x.location.empty() || x.date.empty()) {
        cout << "\nItem name, location and date are required. Report cancelled.\n";
        pauseScreen();
        return;
    }

    x.status = (type == "LOST" ? "OPEN" : "UNCLAIMED");
    items[itemCount++] = x;
    saveItems();

    cout << "\nReport submitted successfully.\nYour Item ID is: " << x.id << "\n";
    pauseScreen();
}

void viewItems(const string &type) {
    heading();
    bool found = false;
    for (int i = 0; i < itemCount; i++) {
        if (items[i].type == type && items[i].status != "RETURNED" && items[i].status != "REMOVED") {
            displayItem(items[i]);
            found = true;
        }
    }
    if (!found) cout << "No " << (type == "LOST" ? "lost" : "found") << " item reports available.\n";
    pauseScreen();
}

void searchItems() {
    heading();
    cout << "Search by:\n1. Item name\n2. Category\n3. Location\n4. Color\n";
    int choice = readInt("Choose: ");
    string key = readLine("Enter search text: ");
    bool found = false;

    for (int i = 0; i < itemCount; i++) {
        if (items[i].status == "RETURNED" || items[i].status == "REMOVED") continue;
        string field;
        if (choice == 1) field = items[i].name;
        else if (choice == 2) field = items[i].category;
        else if (choice == 3) field = items[i].location;
        else if (choice == 4) field = items[i].color;
        else {
            cout << "Invalid choice.\n";
            pauseScreen();
            return;
        }

        if (field.find(key) != string::npos) {
            displayItem(items[i]);
            found = true;
        }
    }
    if (!found) cout << "\nNo matching records found.\n";
    pauseScreen();
}

void findMatches() {
    heading();
    cout << "POSSIBLE LOST & FOUND MATCHES\n";
    bool found = false;

    for (int i = 0; i < itemCount; i++) {
        if (items[i].type != "LOST" || items[i].status != "OPEN") continue;

        for (int j = 0; j < itemCount; j++) {
            if (items[j].type != "FOUND" || items[j].status != "UNCLAIMED") continue;

            int score = 0;
            if (items[i].name == items[j].name) score += 3;
            if (!items[i].category.empty() && items[i].category == items[j].category) score += 2;
            if (!items[i].color.empty() && items[i].color == items[j].color) score += 2;
            if (!items[i].location.empty() && items[i].location == items[j].location) score += 2;

            if (score >= 3) {
                cout << "\nMatch score: " << score << "/9\n";
                cout << "LOST ITEM:";
                displayItem(items[i]);
                cout << "FOUND ITEM:";
                displayItem(items[j]);
                found = true;
            }
        }
    }

    if (!found)
        cout << "\nNo strong matches found yet. Try searching manually or check again later.\n";
    cout << "\nNote: Matches are suggestions only. Verify ownership before returning an item.\n";
    pauseScreen();
}

void submitClaim(int currentUser) {
    heading();
    if (claimCount >= MAX_CLAIMS) {
        cout << "Claim storage is full.\n";
        pauseScreen();
        return;
    }

    int itemId = readInt("Enter the ID of the found item you want to claim: ");
    int index = findItemIndex(itemId);

    if (index == -1 || items[index].type != "FOUND" || items[index].status != "UNCLAIMED") {
        cout << "That found item is unavailable for claiming.\n";
        pauseScreen();
        return;
    }
    if (items[index].reporterId == currentUser) {
        cout << "You cannot claim an item that you reported finding.\n";
        pauseScreen();
        return;
    }

    for (int i = 0; i < claimCount; i++) {
        if (claims[i].itemId == itemId && claims[i].claimantId == currentUser &&
            claims[i].status == "PENDING") {
            cout << "You already have a pending claim for this item.\n";
            pauseScreen();
            return;
        }
    }

    Claim c;
    c.id = nextClaimId++;
    c.itemId = itemId;
    c.claimantId = currentUser;
    c.reason = readLine("Describe a detail that can prove ownership: ");
    if (c.reason.empty()) {
        cout << "A claim explanation is required.\n";
        pauseScreen();
        return;
    }
    c.status = "PENDING";
    claims[claimCount++] = c;
    saveClaims();

    cout << "\nClaim submitted. Claim ID: " << c.id << "\n";
    cout << "An administrator must verify it before the item is returned.\n";
    pauseScreen();
}

void myReports(int currentUser) {
    heading();
    bool found = false;
    cout << "YOUR ITEM REPORTS\n";
    for (int i = 0; i < itemCount; i++) {
        if (items[i].reporterId == currentUser) {
            displayItem(items[i]);
            found = true;
        }
    }
    if (!found) cout << "You have not submitted any item reports.\n";
    pauseScreen();
}

void myClaims(int currentUser) {
    heading();
    bool found = false;
    cout << "YOUR CLAIM REQUESTS\n";
    for (int i = 0; i < claimCount; i++) {
        if (claims[i].claimantId == currentUser) {
            displayClaim(claims[i]);
            found = true;
        }
    }
    if (!found) cout << "You have not submitted any claims.\n";
    pauseScreen();
}

void updateMyReport(int currentUser) {
    heading();
    int id = readInt("Enter your report's Item ID: ");
    int index = findItemIndex(id);
    if (index == -1 || items[index].reporterId != currentUser) {
        cout << "Report not found or you do not own this report.\n";
        pauseScreen();
        return;
    }
    if (items[index].status == "RETURNED" || items[index].status == "REMOVED") {
        cout << "This report can no longer be edited.\n";
        pauseScreen();
        return;
    }

    cout << "Leave a field blank to keep its current value.\n";
    string value;
    value = readLine("Item name (" + items[index].name + "): ");
    if (!value.empty()) items[index].name = value;
    value = readLine("Category (" + items[index].category + "): ");
    if (!value.empty()) items[index].category = value;
    value = readLine("Color (" + items[index].color + "): ");
    if (!value.empty()) items[index].color = value;
    value = readLine("Description (" + items[index].description + "): ");
    if (!value.empty()) items[index].description = value;
    value = readLine("Location (" + items[index].location + "): ");
    if (!value.empty()) items[index].location = value;
    value = readLine("Date (" + items[index].date + "): ");
    if (!value.empty()) items[index].date = value;
    value = readLine("Contact (" + items[index].contact + "): ");
    if (!value.empty()) items[index].contact = value;

    saveItems();
    cout << "\nReport updated successfully.\n";
    pauseScreen();
}

void adminViewUsers() {
    heading();
    cout << "REGISTERED USERS\n";
    for (int i = 0; i < userCount; i++) {
        cout << "\nUser ID: " << users[i].id
             << " | Name: " << users[i].name
             << " | CMS: " << users[i].cms
             << " | Role: " << users[i].role << "\n";
    }
    pauseScreen();
}

void adminViewAllItems() {
    heading();
    if (itemCount == 0) cout << "No item reports in the system.\n";
    for (int i = 0; i < itemCount; i++) displayItem(items[i]);
    pauseScreen();
}

void adminManageClaims() {
    heading();
    bool any = false;
    cout << "CLAIM REQUESTS\n";
    for (int i = 0; i < claimCount; i++) {
        displayClaim(claims[i]);
        any = true;
    }
    if (!any) {
        cout << "No claim requests.\n";
        pauseScreen();
        return;
    }

    int id = readInt("\nEnter Claim ID to review (0 to go back): ");
    if (id == 0) return;
    int ci = findClaimIndex(id);
    if (ci == -1 || claims[ci].status != "PENDING") {
        cout << "Pending claim not found.\n";
        pauseScreen();
        return;
    }

    int choice = readInt("1. Approve and mark item returned\n2. Reject claim\nChoose: ");
    int ii = findItemIndex(claims[ci].itemId);
    if (choice == 1 && ii != -1 && items[ii].status == "UNCLAIMED") {
        claims[ci].status = "APPROVED";
        items[ii].status = "RETURNED";
        cout << "\nClaim approved. Mark the physical handover as complete only after verification.\n";
    } else if (choice == 2) {
        claims[ci].status = "REJECTED";
        cout << "\nClaim rejected.\n";
    } else {
        cout << "\nInvalid choice or item is no longer available.\n";
    }
    saveAll();
    pauseScreen();
}

void adminManageItem() {
    heading();
    int id = readInt("Enter Item ID to manage: ");
    int index = findItemIndex(id);
    if (index == -1) {
        cout << "Item not found.\n";
        pauseScreen();
        return;
    }

    displayItem(items[index]);
    cout << "1. Mark as returned\n2. Reopen / mark unclaimed\n3. Remove report\n0. Cancel\n";
    int choice = readInt("Choose: ");
    if (choice == 1) items[index].status = "RETURNED";
    else if (choice == 2) items[index].status = (items[index].type == "LOST" ? "OPEN" : "UNCLAIMED");
    else if (choice == 3) items[index].status = "REMOVED";
    else return;

    saveItems();
    cout << "Item status updated.\n";
    pauseScreen();
}

void adminStatistics() {
    heading();
    int lost = 0, found = 0, returned = 0, pending = 0, approved = 0;
    for (int i = 0; i < itemCount; i++) {
        if (items[i].type == "LOST" && items[i].status == "OPEN") lost++;
        if (items[i].type == "FOUND" && items[i].status == "UNCLAIMED") found++;
        if (items[i].status == "RETURNED") returned++;
    }
    for (int i = 0; i < claimCount; i++) {
        if (claims[i].status == "PENDING") pending++;
        if (claims[i].status == "APPROVED") approved++;
    }

    cout << "Total registered users : " << userCount << "\n";
    cout << "Open lost reports      : " << lost << "\n";
    cout << "Available found items  : " << found << "\n";
    cout << "Returned items         : " << returned << "\n";
    cout << "Pending claims         : " << pending << "\n";
    cout << "Approved claims        : " << approved << "\n";
    pauseScreen();
}

void studentDashboard(int userId) {
    while (true) {
        heading();
        cout << "Welcome, " << userName(userId) << "\n\n";
        cout << "1. Report a Lost Item\n";
        cout << "2. Report a Found Item\n";
        cout << "3. View Lost Items\n";
        cout << "4. View Found Items\n";
        cout << "5. Search Items\n";
        cout << "6. Find Possible Matches\n";
        cout << "7. Submit a Claim\n";
        cout << "8. View My Reports\n";
        cout << "9. View My Claims\n";
        cout << "10. Update My Report\n";
        cout << "0. Logout\n";

        int choice = readInt("\nEnter choice: ");
        switch (choice) {
            case 1: reportItem(userId, "LOST"); break;
            case 2: reportItem(userId, "FOUND"); break;
            case 3: viewItems("LOST"); break;
            case 4: viewItems("FOUND"); break;
            case 5: searchItems(); break;
            case 6: findMatches(); break;
            case 7: submitClaim(userId); break;
            case 8: myReports(userId); break;
            case 9: myClaims(userId); break;
            case 10: updateMyReport(userId); break;
            case 0: return;
            default: cout << "Invalid choice.\n"; pauseScreen();
        }
    }
}

void adminDashboard() {
    while (true) {
        heading();
        cout << "                 ADMIN DASHBOARD\n\n";
        cout << "1. View All Users\n";
        cout << "2. View All Item Reports\n";
        cout << "3. Manage Item Status\n";
        cout << "4. Review Claims\n";
        cout << "5. System Statistics\n";
        cout << "0. Logout\n";

        int choice = readInt("\nEnter choice: ");
        switch (choice) {
            case 1: adminViewUsers(); break;
            case 2: adminViewAllItems(); break;
            case 3: adminManageItem(); break;
            case 4: adminManageClaims(); break;
            case 5: adminStatistics(); break;
            case 0: return;
            default: cout << "Invalid choice.\n"; pauseScreen();
        }
    }
}

void createDefaultAdmin() {
    for (int i = 0; i < userCount; i++)
        if (users[i].role == "ADMIN") return;

    if (userCount < MAX_USERS) {
        User admin;
        admin.id = nextUserId++;
        admin.name = "SmartFind Administrator";
        admin.cms = "admin";
        admin.password = "iba123";
        admin.role = "ADMIN";
        users[userCount++] = admin;
        saveUsers();
    }
}

int main() {
    loadUsers();
    loadItems();
    loadClaims();
    createDefaultAdmin();

    while (true) {
        heading();
        cout << "                 WELCOME TO SMARTFIND\n\n";
        cout << "1. Student Registration\n";
        cout << "2. Student Login\n";
        cout << "3. Admin Login\n";
        cout << "0. Exit\n";

        int choice = readInt("\nEnter choice: ");
        if (choice == 1) {
            registerStudent();
        } else if (choice == 2) {
            int id = login();
            if (id != -1) studentDashboard(id);
        } else if (choice == 3) {
            int id = login();
            if (id != -1) adminDashboard();
        } else if (choice == 0) {
            saveAll();
            cout << "\nThank you for using SMARTFIND - Sukkur IBA.\n";
            break;
        } else {
            cout << "Invalid choice.\n";
            pauseScreen();
        }
    }
    return 0;
}
