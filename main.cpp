/*
============================================================
                    UniShare
        University Resource & Study Sharing System
============================================================
*/

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <queue>
#include <stack>
#include <algorithm>
#include <iomanip>
#include <ctime>
#include <cctype>
#include <limits>

using namespace std;

// ========================= UTILITIES =========================

void clearInput()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void printDoubleLine() {
    cout << "==================================================================\n";
}

void printSingleLine() {
    cout << "------------------------------------------------------------------\n";
}

int readInt(const string& prompt, int minValue = -1, int maxValue = -1)
{
    int value;
    while (true)
    {
        cout << prompt;
        if (cin >> value)
        {
            clearInput();
            if ((minValue == -1 || value >= minValue) &&
                (maxValue == -1 || value <= maxValue))
                return value;
        }
        cout << " [!] Invalid input. Try again.\n";
        clearInput();
    }
}

double readDouble(const string& prompt, double minValue = 0)
{
    double value;
    while (true)
    {
        cout << prompt;
        if (cin >> value)
        {
            clearInput();
            if (value >= minValue)
                return value;
        }
        cout << " [!] Invalid amount.\n";
        clearInput();
    }
}

string readLine(const string& prompt)
{
    string value;
    cout << prompt;
    getline(cin, value);
    return value;
}

string sanitize(string value)
{
    replace(value.begin(), value.end(), '|', '/');
    return value;
}

string now()
{
    time_t t = time(nullptr);
    tm* local = localtime(&t);

    stringstream ss;
    ss << setfill('0')
       << 1900 + local->tm_year << "-"
       << setw(2) << 1 + local->tm_mon << "-"
       << setw(2) << local->tm_mday << " "
       << setw(2) << local->tm_hour << ":"
       << setw(2) << local->tm_min;

    return ss.str();
}

string makeID(const string& prefix, int& counter)
{
    return prefix + to_string(++counter);
}

string makeQR(const string& transactionID)
{
    return "UNISHARE-QR-" + transactionID;
}

vector<string> split(const string& line, char delimiter = '|')
{
    vector<string> parts;
    string part;
    stringstream ss(line);

    while (getline(ss, part, delimiter))
        parts.push_back(part);

    return parts;
}

// ========================= STUDENT =========================

class Student
{
private:
    string id, name, email, password, department;
    int year;
    string phone, studentCard;
    int trustScore;

public:
    Student() : year(1), trustScore(100) {}

    Student(string i, string n, string e, string p,
            string d, int y, string ph, string card,
            int score = 100)
        : id(i), name(n), email(e), password(p),
          department(d), year(y), phone(ph),
          studentCard(card), trustScore(score) {}

    string getID() const { return id; }
    string getName() const { return name; }
    string getEmail() const { return email; }
    string getPassword() const { return password; }
    string getDepartment() const { return department; }
    int getYear() const { return year; }
    string getPhone() const { return phone; }
    string getCard() const { return studentCard; }
    int getTrust() const { return trustScore; }

    void changeTrust(int amount)
    {
        trustScore = max(0, min(100, trustScore + amount));
    }

    void displayPublic() const
    {
        cout << " │ Student ID : " << id << "\n";
        cout << " │ Name       : " << name << "\n";
        cout << " │ Department : " << department << "\n";
        cout << " │ Year       : " << year << "\n";
        cout << " │ Trust Score: " << trustScore << "/100\n";
    }

    void displayPrivate() const
    {
        displayPublic();
        cout << " │ Email      : " << email << "\n";
        cout << " │ Phone      : " << phone << "\n";
        cout << " │ ID Card No : " << studentCard << "\n";
    }

    string serialize() const
    {
        return id + "|" + name + "|" + email + "|" + password + "|" +
               department + "|" + to_string(year) + "|" + phone + "|" +
               studentCard + "|" + to_string(trustScore);
    }

    static bool deserialize(const string& line, Student& s)
    {
        vector<string> p = split(line);
        if (p.size() != 9) return false;

        try
        {
            s = Student(p[0], p[1], p[2], p[3], p[4],
                        stoi(p[5]), p[6], p[7], stoi(p[8]));
            return true;
        }
        catch (...)
        {
            return false;
        }
    }
};

// ========================= GENERIC LINKED LIST =========================

template <typename T>
class LinkedList
{
private:
    struct Node
    {
        T data;
        Node* next;

        Node(const T& value) : data(value), next(nullptr) {}
    };

    Node* head = nullptr;

public:
    ~LinkedList() { clear(); }

    void add(const T& value)
    {
        Node* n = new Node(value);
        if (!head) { head = n; return; }
        Node* current = head;
        while (current->next) current = current->next;
        current->next = n;
    }

    T* findByID(const string& id)
    {
        Node* current = head;
        while (current)
        {
            if (current->data.getID() == id) return &current->data;
            current = current->next;
        }
        return nullptr;
    }

    template <typename Function>
    void forEach(Function function)
    {
        Node* current = head;
        while (current)
        {
            function(current->data);
            current = current->next;
        }
    }

    void clear()
    {
        while (head)
        {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

// ========================= RESOURCE =========================

class Resource
{
private:
    string id, ownerID, name, category, condition;
    string description, location, contact, status;

public:
    Resource() {}

    Resource(string i, string owner, string n, string cat,
             string cond, string desc, string loc,
             string phone, string st = "Available")
        : id(i), ownerID(owner), name(n), category(cat),
          condition(cond), description(desc), location(loc),
          contact(phone), status(st) {}

    string getID() const { return id; }
    string getOwnerID() const { return ownerID; }
    string getName() const { return name; }
    string getCategory() const { return category; }
    string getCondition() const { return condition; }
    string getDescription() const { return description; }
    string getLocation() const { return location; }
    string getContact() const { return contact; }
    string getStatus() const { return status; }

    void setStatus(const string& s) { status = s; }

    void displayPublic() const
    {
        cout << " ┌────────────────────────────────────────────────\n";
        cout << " │ Resource ID : " << id << "\n";
        cout << " │ Name        : " << name << "\n";
        cout << " │ Category    : " << category << "\n";
        cout << " │ Condition   : " << condition << "\n";
        cout << " │ Description : " << description << "\n";
        cout << " │ Location    : " << location << "\n";
        cout << " │ Status      : " << status << "\n";
        cout << " └────────────────────────────────────────────────\n";
    }

    void displayPrivate() const
    {
        cout << " ┌────────────────────────────────────────────────\n";
        cout << " │ Resource ID : " << id << "\n";
        cout << " │ Name        : " << name << "\n";
        cout << " │ Category    : " << category << "\n";
        cout << " │ Condition   : " << condition << "\n";
        cout << " │ Location    : " << location << "\n";
        cout << " │ Status      : " << status << "\n";
        cout << " │ Owner ID    : " << ownerID << "\n";
        cout << " │ Contact     : " << contact << "\n";
        cout << " └────────────────────────────────────────────────\n";
    }

    string serialize() const
    {
        return id + "|" + ownerID + "|" + name + "|" + category + "|" +
               condition + "|" + description + "|" + location + "|" +
               contact + "|" + status;
    }

    static bool deserialize(const string& line, Resource& r)
    {
        vector<string> p = split(line);
        if (p.size() != 9) return false;
        r = Resource(p[0], p[1], p[2], p[3], p[4], p[5], p[6], p[7], p[8]);
        return true;
    }
};

// ========================= CATEGORY BST =========================

class CategoryBST
{
private:
    struct Node
    {
        string value;
        Node* left;
        Node* right;
        Node(const string& v) : value(v), left(nullptr), right(nullptr) {}
    };

    Node* root = nullptr;

    Node* insert(Node* node, const string& value)
    {
        if (!node) return new Node(value);
        if (value < node->value) node->left = insert(node->left, value);
        else if (value > node->value) node->right = insert(node->right, value);
        return node;
    }

    void inorder(Node* node) const
    {
        if (!node) return;
        inorder(node->left);
        cout << "  • " << node->value << "\n";
        inorder(node->right);
    }

    void destroy(Node* node)
    {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    ~CategoryBST() { destroy(root); }
    void insert(const string& value) { root = insert(root, value); }

    void display() const
    {
        cout << "\n┌────────────────────────────────────────────────┐\n";
        cout << "│        RESOURCE CATEGORIES (BST INORDER)       │\n";
        cout << "└────────────────────────────────────────────────┘\n";
        inorder(root);
        printSingleLine();
    }
};

// ========================= RESERVATION QUEUE =========================

struct Reservation
{
    string studentID;
    string resourceID;
    string time;
    Reservation() {}
    Reservation(string s, string r) : studentID(s), resourceID(r), time(now()) {}
};

class ReservationSystem
{
private:
    vector<pair<string, queue<Reservation>>> queues;

    queue<Reservation>* getQueue(const string& resourceID)
    {
        for (auto& item : queues)
            if (item.first == resourceID) return &item.second;
        queues.push_back({resourceID, queue<Reservation>()});
        return &queues.back().second;
    }

public:
    void enqueue(const Reservation& r) { getQueue(r.resourceID)->push(r); }

    bool hasNext(const string& resourceID)
    {
        for (auto& item : queues)
            if (item.first == resourceID) return !item.second.empty();
        return false;
    }

    Reservation next(const string& resourceID)
    {
        for (auto& item : queues)
        {
            if (item.first == resourceID && !item.second.empty())
            {
                Reservation r = item.second.front();
                item.second.pop();
                return r;
            }
        }
        return Reservation();
    }

    void display(const string& resourceID = "")
    {
        cout << "\n┌────────────────────────────────────────────────┐\n";
        cout << "│               RESERVATION QUEUES               │\n";
        cout << "└────────────────────────────────────────────────┘\n";
        bool found = false;

        for (auto& item : queues)
        {
            if (!resourceID.empty() && item.first != resourceID) continue;
            found = true;
            queue<Reservation> copy = item.second;
            cout << " ▶ Resource ID: " << item.first << "\n";
            if (copy.empty()) { cout << "   └─ Queue is empty.\n"; continue; }
            int pos = 1;
            while (!copy.empty())
            {
                cout << "   └─ Pos " << pos++ << " | Student: " << copy.front().studentID 
                     << " | Date: " << copy.front().time << "\n";
                copy.pop();
            }
        }
        if (!found) cout << " [i] No active reservation queues.\n";
        printSingleLine();
    }
};

// ========================= TRANSACTION =========================

class Transaction
{
private:
    string id, resourceID, ownerID, borrowerID;
    string borrowedAt, returnedAt;
    string status, qrToken;
    string borrowCondition, returnCondition;
    double fine;
    string fineStatus;

public:
    Transaction() : fine(0), fineStatus("No Fine") {}

    Transaction(string i, string r, string o, string b, string condition)
        : id(i), resourceID(r), ownerID(o), borrowerID(b),
          borrowedAt(now()), returnedAt(""), status("Borrowed"),
          qrToken(makeQR(i)), borrowCondition(condition),
          returnCondition(""), fine(0), fineStatus("No Fine") {}

    string getID() const { return id; }
    string getResourceID() const { return resourceID; }
    string getOwnerID() const { return ownerID; }
    string getBorrowerID() const { return borrowerID; }
    string getStatus() const { return status; }
    string getQR() const { return qrToken; }
    double getFine() const { return fine; }
    string getFineStatus() const { return fineStatus; }

    void returnResource(const string& condition)
    {
        returnCondition = condition;
        returnedAt = now();
        status = "Returned";
    }
    void setFine(double amount) { fine = amount; fineStatus = "Unpaid"; }
    void payFine() { fineStatus = "Paid"; }

    void display() const
    {
        cout << " ┌────────────────────────────────────────────────\n";
        cout << " │ Transaction ID : " << id << "\n";
        cout << " │ Resource ID    : " << resourceID << "\n";
        cout << " │ Borrower ID    : " << borrowerID << "\n";
        cout << " │ Status         : " << status << "\n";
        cout << " │ Token String   : " << qrToken << "\n";
        cout << " │ Fine Details   : Rs. " << fixed << setprecision(2) << fine << " (" << fineStatus << ")\n";
        cout << " └────────────────────────────────────────────────\n";
    }

    string serialize() const
    {
        return id + "|" + resourceID + "|" + ownerID + "|" +
               borrowerID + "|" + borrowedAt + "|" + returnedAt + "|" +
               status + "|" + qrToken + "|" + borrowCondition + "|" +
               returnCondition + "|" + to_string(fine) + "|" + fineStatus;
    }

    static bool deserialize(const string& line, Transaction& t)
    {
        vector<string> p = split(line);
        if (p.size() != 12) return false;
        try {
            t.id = p[0]; t.resourceID = p[1]; t.ownerID = p[2]; t.borrowerID = p[3];
            t.borrowedAt = p[4]; t.returnedAt = p[5]; t.status = p[6]; t.qrToken = p[7];
            t.borrowCondition = p[8]; t.returnCondition = p[9]; t.fine = stod(p[10]); t.fineStatus = p[11];
            return true;
        } catch (...) { return false; }
    }
};

// ========================= DAMAGE CLAIM =========================

class DamageClaim
{
private:
    string id, transactionID, resourceID, ownerID, borrowerID, description, evidencePath, automatedReviewStatus, status, appealText;
    double fine;

public:
    DamageClaim() : fine(0) {}

    DamageClaim(string i, string t, string r, string o, string b, string d, string e)
        : id(i), transactionID(t), resourceID(r), ownerID(o), borrowerID(b),
          description(d), evidencePath(e), automatedReviewStatus("Pending"), status("Pending"), appealText(""), fine(0) {}

    string getID() const { return id; }
    string getTransactionID() const { return transactionID; }
    string getOwnerID() const { return ownerID; }
    string getBorrowerID() const { return borrowerID; }
    string getStatus() const { return status; }
    double getFine() const { return fine; }

    void automatedReview()
    {
        string text = description;
        transform(text.begin(), text.end(), text.begin(), [](unsigned char c) { return tolower(c); });
        if (evidencePath.empty()) automatedReviewStatus = "Insufficient Evidence";
        else if (text.find("broken") != string::npos || text.find("crack") != string::npos)
            automatedReviewStatus = "Flagged Damage - Review Needed";
        else automatedReviewStatus = "System Pass - Check Needed";
    }

    void approve(double amount) { fine = amount; status = "Approved"; }
    void reject() { status = "Rejected"; }
    void appeal(const string& text) { appealText = text; status = "Appealed"; }
    void finalize() { status = "Finalized"; }

    void display() const
    {
        cout << " ┌────────────────────────────────────────────────\n";
        cout << " │ Claim ID       : " << id << "\n";
        cout << " │ Transaction ID : " << transactionID << "\n";
        cout << " │ Description    : " << description << "\n";
        cout << " │ Auto Review    : " << automatedReviewStatus << "\n";
        cout << " │ Status         : " << status << "\n";
        cout << " │ Fine Assigned  : Rs. " << fine << "\n";
        if(!appealText.empty()) cout << " │ Appeal Text   : " << appealText << "\n";
        cout << " └────────────────────────────────────────────────\n";
    }

    string serialize() const
    {
        return id + "|" + transactionID + "|" + resourceID + "|" + ownerID + "|" + borrowerID + "|" + 
               description + "|" + evidencePath + "|" + automatedReviewStatus + "|" + status + "|" + to_string(fine) + "|" + appealText;
    }

    static bool deserialize(const string& line, DamageClaim& c)
    {
        vector<string> p = split(line);
        if (p.size() != 11) return false;
        try {
            c.id = p[0]; c.transactionID = p[1]; c.resourceID = p[2]; c.ownerID = p[3]; c.borrowerID = p[4];
            c.description = p[5]; c.evidencePath = p[6]; c.automatedReviewStatus = p[7]; c.status = p[8];
            c.fine = stod(p[9]); c.appealText = p[10];
            return true;
        } catch (...) { return false; }
    }
};

// ========================= STUDY REQUEST =========================

class StudyRequest
{
private:
    string id, requesterID, subject, topic, mode, status, matchedStudentID, requesterFeedback, helperFeedback;

public:
    StudyRequest() {}

    StudyRequest(string i, string r, string s, string t, string m)
        : id(i), requesterID(r), subject(s), topic(t), mode(m), status("Open"), matchedStudentID(""), requesterFeedback(""), helperFeedback("") {}

    string getID() const { return id; }
    string getRequesterID() const { return requesterID; }
    string getMatchedStudentID() const { return matchedStudentID; }
    string getStatus() const { return status; }
    string getSubject() const { return subject; }

    void match(const string& studentID) { matchedStudentID = studentID; status = "Matched"; }
    void dispute(const string& feedback) { requesterFeedback = feedback; status = "Disputed"; }

    void display() const
    {
        cout << " ┌────────────────────────────────────────────────\n";
        cout << " │ Request ID  : " << id << "\n";
        cout << " │ Requester ID: " << requesterID << "\n";
        cout << " │ Subject     : " << subject << "\n";
        cout << " │ Topic       : " << topic << "\n";
        cout << " │ Mode        : " << mode << "\n";
        cout << " │ Status      : " << status << "\n";
        if(!matchedStudentID.empty()) cout << " │ Matched With: " << matchedStudentID << "\n";
        cout << " └────────────────────────────────────────────────\n";
    }

    string serialize() const
    {
        return id + "|" + requesterID + "|" + subject + "|" + topic + "|" + mode + "|" + status + "|" + matchedStudentID + "|" + requesterFeedback + "|" + helperFeedback;
    }

    static bool deserialize(const string& line, StudyRequest& r)
    {
        vector<string> p = split(line);
        if (p.size() != 9) return false;
        r.id = p[0]; r.requesterID = p[1]; r.subject = p[2]; r.topic = p[3]; r.mode = p[4]; r.status = p[5]; r.matchedStudentID = p[6]; r.requesterFeedback = p[7]; r.helperFeedback = p[8];
        return true;
    }
};

// ========================= REVIEW =========================

class Review
{
private:
    string id, fromID, toID, targetType, comment;
    int rating;

public:
    Review() : rating(0) {}
    Review(string i, string f, string t, string type, int r, string c)
        : id(i), fromID(f), toID(t), targetType(type), comment(c), rating(r) {}

    string serialize() const { return id + "|" + fromID + "|" + toID + "|" + targetType + "|" + to_string(rating) + "|" + comment; }

    static bool deserialize(const string& line, Review& r)
    {
        vector<string> p = split(line);
        if (p.size() != 6) return false;
        r.id = p[0]; r.fromID = p[1]; r.toID = p[2]; r.targetType = p[3]; r.rating = stoi(p[4]); r.comment = p[5];
        return true;
    }

    void display() const { cout << "  ★ [" << rating << "/5] From: " << fromID << " -> To: " << toID << " | Notes: " << comment << "\n"; }
};

// ========================= GLOBAL DATA =========================

LinkedList<Student> students;
LinkedList<Resource> resources;
LinkedList<Transaction> transactions;
LinkedList<DamageClaim> claims;
LinkedList<StudyRequest> studyRequests;
LinkedList<Review> reviews;

CategoryBST categories;
ReservationSystem reservations;

int resourceCounter = 5000;
int transactionCounter = 8000;
int claimCounter = 9000;
int studyCounter = 7000;
int reviewCounter = 6000;

// ========================= PERSISTENCE =========================

template <typename T>
void saveList(const string& filename, LinkedList<T>& list)
{
    ofstream file(filename);
    list.forEach([&](T& item) { file << item.serialize() << "\n"; });
}

void loadAll()
{
    string line;
    ifstream sf("students.txt");
    while (getline(sf, line)) { Student s; if (Student::deserialize(line, s)) students.add(s); }
    ifstream rf("resources.txt");
    while (getline(rf, line)) { Resource r; if (Resource::deserialize(line, r)) { resources.add(r); categories.insert(r.getCategory()); } }
    ifstream tf("transactions.txt");
    while (getline(tf, line)) { Transaction t; if (Transaction::deserialize(line, t)) transactions.add(t); }
    ifstream cf("claims.txt");
    while (getline(cf, line)) { DamageClaim c; if (DamageClaim::deserialize(line, c)) claims.add(c); }
    ifstream stf("study_requests.txt");
    while (getline(stf, line)) { StudyRequest r; if (StudyRequest::deserialize(line, r)) studyRequests.add(r); }
    ifstream rvf("reviews.txt");
    while (getline(rvf, line)) { Review r; if (Review::deserialize(line, r)) reviews.add(r); }
}

void saveAll()
{
    saveList("students.txt", students);
    saveList("resources.txt", resources);
    saveList("transactions.txt", transactions);
    saveList("claims.txt", claims);
    saveList("study_requests.txt", studyRequests);
    saveList("reviews.txt", reviews);
}

// ========================= LOGIC LAYER =========================

void showPolicy()
{
    cout << "\n==================================================\n";
    cout << "                UniShare Policy\n";
    cout << "==================================================\n";
    cout << " 1. Only university students may use UniShare.\n";
    cout << " 2. Users must agree to the policy during registration.\n";
    cout << " 3. Shared items must be returned in good condition.\n";
    cout << " 12. Study matches can be disputed if unfair.\n";
    cout << "==================================================\n";
}

void registerStudent()
{
    cout << "\n================ Registration ================\n\n";
    string id = sanitize(readLine(" Student ID             : "));
    if (students.findByID(id)) { cout << " [!] Record already exists.\n"; return; }
    string name = sanitize(readLine(" Name                   : "));
    string email = sanitize(readLine(" University Email       : "));
    string password = sanitize(readLine(" Password               : "));
    string dept = sanitize(readLine(" Department             : "));
    int year = readInt(" Year                   : ", 1, 5);
    string phone = sanitize(readLine(" Phone Number           : "));
    string card = sanitize(readLine(" Student ID Card Number : "));

    showPolicy();
    string agreement = readLine(" Type AGREE to continue : ");
    if (agreement != "AGREE") { cout << " [!] Registration cancelled.\n"; return; }

    students.add(Student(id, name, email, password, dept, year, phone, card));
    saveAll();
    cout << "\n [*] Registration successful.\n";
}

Student* loginStudent()
{
    cout << "\n================ Student Login ================\n\n";
    string id = readLine(" Student ID : ");
    string pass = readLine(" Password   : ");
    Student* s = students.findByID(id);
    if (s && s->getPassword() == pass) { cout << " \n[*] Login successful.\n"; return s; }
    cout << " [!] Invalid runtime credentials.\n";
    return nullptr;
}

void addResource(Student* user)
{
    cout << "\n================ Add Resource ================\n\n";
    string name = sanitize(readLine(" Resource Name             : "));
    string cat = sanitize(readLine(" Category                  : "));
    string cond = sanitize(readLine(" Current Condition         : "));
    string desc = sanitize(readLine(" Description               : "));
    string loc = sanitize(readLine(" Pickup / Meeting Location : "));

    string id = makeID("RES-", resourceCounter);
    resources.add(Resource(id, user->getID(), name, cat, cond, desc, loc, user->getPhone()));
    categories.insert(cat);
    saveAll();
    cout << "\n [*] Resource added successfully. ID: " << id << "\n";
}

void borrowResource(Student* borrower)
{
    cout << "\n================ Borrow Resource ================\n\n";
    string rID = readLine(" Enter Resource ID to borrow: ");
    Resource* r = resources.findByID(rID);
    if (!r) { cout << " [!] Item not found.\n"; return; }
    if (r->getOwnerID() == borrower->getID()) { cout << " [!] Ownership error: Cannot borrow own listing.\n"; return; }

    if (r->getStatus() != "Available")
    {
        cout << " [i] Current status: Unavailable.\n";
        string ans = readLine(" Join FIFO allocation queue? (Y/N): ");
        if (!ans.empty() && toupper(ans[0]) == 'Y')
        {
            reservations.enqueue(Reservation(borrower->getID(), rID));
            cout << " [*] Pushed into reservation stack ledger.\n";
        }
        return;
    }

    string cond = sanitize(readLine(" Verify setup/current condition: "));
    string tID = makeID("TXN-", transactionCounter);
    transactions.add(Transaction(tID, rID, r->getOwnerID(), borrower->getID(), cond));
    r->setStatus("Borrowed");
    saveAll();

    Transaction* t = transactions.findByID(tID);
    cout << "\n [*] Booking Success! Token Key: " << t->getQR() << "\n";
}

void returnResource(Student* borrower)
{
    cout << "\n================ Return Resource ================\n\n";
    string tID = readLine(" Enter Active Transaction ID: ");
    Transaction* t = transactions.findByID(tID);
    if (!t || t->getBorrowerID() != borrower->getID() || t->getStatus() != "Borrowed") { cout << " [!] Operational record error.\n"; return; }

    string qr = readLine(" Enter QR Verification Token: ");
    if (qr != t->getQR()) { cout << " [!] Verification failed.\n"; return; }

    string cond = sanitize(readLine(" Final checked return condition: "));
    Resource* r = resources.findByID(t->getResourceID());
    if (r) r->setStatus("Available");
    t->returnResource(cond);
    saveAll();
    cout << " [*] Return sequence processed successfully.\n";
}

void createDamageClaim(Student* owner)
{
    cout << "\n================ Create Damage Claim ================\n\n";
    string tID = readLine(" Transaction ID: ");
    Transaction* t = transactions.findByID(tID);
    if (!t || t->getOwnerID() != owner->getID() || t->getStatus() != "Returned") { cout << " [!] Claim verification criteria error.\n"; return; }

    string desc = sanitize(readLine(" Damage Description: "));
    string ev = sanitize(readLine(" Evidence File Path/Name: "));
    string cID = makeID("CLM-", claimCounter);

    DamageClaim c(cID, tID, t->getResourceID(), t->getOwnerID(), t->getBorrowerID(), desc, ev);
    c.automatedReview();
    claims.add(c);
    saveAll();
    cout << " [*] Claim system logging success. Admin routing active.\n";
}

void appealClaim(Student* borrower)
{
    cout << "\n================ Appeal Damage Claim ================\n\n";
    string cID = readLine(" Claim ID: ");
    DamageClaim* c = claims.findByID(cID);
    if (!c || c->getBorrowerID() != borrower->getID() || c->getStatus() != "Approved") { cout << " [!] Invalid operational reference parameters.\n"; return; }

    string exp = sanitize(readLine(" Appeal Explanation Details: "));
    c->appeal(exp);
    saveAll();
    cout << " [*] Appeal pipeline updated.\n";
}

void createStudyRequest(Student* user)
{
    cout << "\n================ Create Study Request ================\n\n";
    string sub = sanitize(readLine(" Subject        : "));
    string top = sanitize(readLine(" Topic          : "));
    string mode = sanitize(readLine(" Preferred Mode : "));

    string id = makeID("STUDY-", studyCounter);
    studyRequests.add(StudyRequest(id, user->getID(), sub, top, mode));
    saveAll();
    cout << " [*] Network allocation slot created. ID: " << id << "\n";
}

void matchStudyRequest(Student* helper)
{
    cout << "\n================ Match Study Request ================\n\n";
    string rID = readLine(" Target Request ID: ");
    StudyRequest* r = studyRequests.findByID(rID);
    if (!r || r->getRequesterID() == helper->getID() || r->getStatus() != "Open") { cout << " [!] Match sequence routing error.\n"; return; }

    r->match(helper->getID());
    saveAll();
    cout << " [*] Study network linkage connection secured.\n";
}

void studentMenu(Student* user)
{
    int choice;
    do
    {
        cout << "\n================ STUDENT DASHBOARD ================\n";
        cout << " Welcome, " << user->getName() << "\n";
        cout << " Trust Score: " << user->getTrust() << "/100\n";
        printSingleLine();
        cout << "  1. View My Profile          10. Create Damage Claim\n";
        cout << "  2. Add Resource             11. Appeal Damage Claim\n";
        cout << "  3. View All Resources       12. Pay Fine\n";
        cout << "  4. Search Resources         13. Create Study Request\n";
        cout << "  5. Borrow Resource          14. Search Study Requests\n";
        cout << "  6. Return Resource          15. Match Study Request\n";
        cout << "  7. Transaction History      16. Submit Study Dispute\n";
        cout << "  8. View Reservation Queues  17. Give Student Review\n";
        cout << "  9. View Categories          18. Logout\n";
        printDoubleLine();
        choice = readInt(" Choice: ", 1, 18);

        if (choice == 1) user->displayPrivate();
        else if (choice == 2) addResource(user);
        else if (choice == 3) { resources.forEach([](Resource& r){ r.displayPublic(); }); }
        else if (choice == 4) {
            string kw = readLine(" Search keyword: ");
            resources.forEach([&](Resource& r){ if(r.getName().find(kw) != string::npos) r.displayPublic(); });
        }
        else if (choice == 5) borrowResource(user);
        else if (choice == 6) returnResource(user);
        else if (choice == 7) { transactions.forEach([&](Transaction& t){ if(t.getBorrowerID()==user->getID()||t.getOwnerID()==user->getID()) t.display(); }); }
        else if (choice == 8) reservations.display();
        else if (choice == 9) categories.display();
        else if (choice == 10) createDamageClaim(user);
        else if (choice == 11) appealClaim(user);
        else if (choice == 12) {
            transactions.forEach([&](Transaction& t){ if(t.getBorrowerID()==user->getID() && t.getFineStatus()=="Unpaid") { t.display(); if(readLine("Pay? (Y/N): ")=="Y") t.payFine(); } });
            saveAll();
        }
        else if (choice == 13) createStudyRequest(user);
        else if (choice == 14) {
            string sb = readLine(" Subject name: ");
            studyRequests.forEach([&](StudyRequest& r){ if(r.getSubject()==sb && r.getStatus()=="Open") r.display(); });
        }
        else if (choice == 15) matchStudyRequest(user);
        else if (choice == 16) {
            string id = readLine(" Request ID: "); StudyRequest* r = studyRequests.findByID(id);
            if(r) { r->dispute(readLine(" Reason for dispute: ")); saveAll(); cout << " [*] Dispatched to central audit panel.\n"; }
        }
        else if (choice == 17) {
            string target = readLine(" Student ID to Review: "); int score = readInt(" Score (1-5): ", 1, 5);
            reviews.add(Review(makeID("REV-", reviewCounter), user->getID(), target, "Peer", score, readLine(" Comment: ")));
            Student* ts = students.findByID(target); if(ts) ts->changeTrust(score >= 4 ? 2 : -2);
            saveAll(); cout << " [*] Ledger updated.\n";
        }
    } while (choice != 18);
}

// ========================= ADMIN LAYER =========================

void adminMenu()
{
    int choice;
    do
    {
        cout << "\n================ ADMIN DASHBOARD ================\n";
        cout << " Secure Administrative Master Console Registry\n";
        printSingleLine();
        cout << "  1. View Students            6. View Study System Audits\n";
        cout << "  2. View Resources           7. View Categories Tree\n";
        cout << "  3. View Activity Logs       8. View Active Queues\n";
        cout << "  4. View Open Damage Claims  9. View Peer Reviews Log\n";
        cout << "  5. Process Claims Board    10. Master System Logout\n";
        printDoubleLine();
        choice = readInt(" Choice: ", 1, 10);

        if (choice == 1) students.forEach([](Student& s){ s.displayPrivate(); });
        else if (choice == 2) resources.forEach([](Resource& r){ r.displayPrivate(); });
        else if (choice == 3) transactions.forEach([](Transaction& t){ t.display(); });
        else if (choice == 4) claims.forEach([](DamageClaim& c){ c.display(); });
        else if (choice == 5) {
            string id = readLine(" Claim ID: "); DamageClaim* c = claims.findByID(id);
            if(c) {
                int action = readInt(" 1. Approve Fine\n 2. Reject Case\n Action: ", 1, 2);
                if(action == 1) { double f = readDouble(" Fine amount: Rs. "); c->approve(f); Transaction* t = transactions.findByID(c->getTransactionID()); if(t) t->setFine(f); }
                else c->reject();
                saveAll(); cout << " [*] Configuration updated.\n";
            }
        }
        else if (choice == 6) studyRequests.forEach([](StudyRequest& r){ r.display(); });
        else if (choice == 7) categories.display();
        else if (choice == 8) reservations.display();
        else if (choice == 9) reviews.forEach([](Review& r){ r.display(); });
    } while (choice != 10);
}

// ========================= MAIN CONTROL RING =========================

int main()
{
    categories.insert("Books"); categories.insert("Electronics"); categories.insert("Stationery"); categories.insert("Calculators");
    loadAll();

    int choice;
    do
    {
        cout << "\n====================================================\n";
        cout << "                    UniShare\n";
        cout << "        University Sharing & Study Platform\n";
        cout << "====================================================\n";
        cout << "\n================ MAIN MENU ================\n";
        cout << "  1. Student Registration\n";
        cout << "  2. Student Login\n";
        cout << "  3. Admin Login\n";
        cout << "  4. View Policy\n";
        cout << "  5. View Categories\n";
        cout << "  6. Exit\n";
        printDoubleLine();
        choice = readInt(" Choice: ", 1, 6);

        if (choice == 1) registerStudent();
        else if (choice == 2) { Student* u = loginStudent(); if (u) studentMenu(u); }
        else if (choice == 3) { if (readLine(" User: ")=="admin" && readLine(" Pass: ")=="admin123") adminMenu(); else cout<<" [!] Refused.\n"; }
        else if (choice == 4) showPolicy();
        else if (choice == 5) categories.display();
        else if (choice == 6) { saveAll(); cout << " \n[*] Pipeline system closed safely.\n"; }
    } while (choice != 6);

    return 0;
}