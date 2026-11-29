// Student Management System Project
#include <iostream>
#include <string>
#include <iomanip>
#include <sstream>
#include <limits>
#include <algorithm>

using namespace std;

// ---------- Common input and display functions ----------
string readText(const string& prompt) {
    string value;
    do {
        cout << prompt;
        getline(cin, value);
        if (value.empty()) cout << "This field cannot be empty.\n";
    } while (value.empty());
    return value;
}

int readInt(const string& prompt) {
    string line; int value; char extra;
    while (true) {
        cout << prompt; getline(cin, line);
        stringstream in(line);
        if (in >> value && !(in >> extra)) return value;
        cout << "Enter a valid whole number.\n";
    }
}

double readDouble(const string& prompt) {
    string line; double value; char extra;
    while (true) {
        cout << prompt; getline(cin, line);
        stringstream in(line);
        if (in >> value && !(in >> extra)) return value;
        cout << "Enter a valid number.\n";
    }
}

struct Student {
    string id, name, department;
    int year = 1;
    double gpa = 0.0;
};

Student inputStudent() {
    Student s;
    cout << "\n--- Enter Student Information ---\n";
    s.id = readText("Student ID: ");
    s.name = readText("Full name: ");
    s.department = readText("Department: ");
    do {
        s.year = readInt("Year of study: ");
        if (s.year <= 0) cout << "Year must be positive.\n";
    } while (s.year <= 0);
    do {
        s.gpa = readDouble("GPA (0.00 - 4.00): ");
        if (s.gpa < 0 || s.gpa > 4) cout << "GPA must be between 0.00 and 4.00.\n";
    } while (s.gpa < 0 || s.gpa > 4);
    return s;
}

void printHeader() {
    cout << left << setw(15) << "STUDENT ID" << setw(25) << "FULL NAME"
         << setw(22) << "DEPARTMENT" << setw(10) << "YEAR" << "GPA\n";
    cout << string(82, '-') << '\n';
}

void printStudent(const Student& s) {
    cout << left << setw(15) << s.id << setw(25) << s.name
         << setw(22) << s.department << setw(10) << s.year
         << fixed << setprecision(2) << s.gpa << '\n';
}

// ---------- 1. Doubly Linked List: main student database ----------
class DoublyLinkedList {
    struct Node {
        Student data;
        Node *prev, *next;
        explicit Node(const Student& s) : data(s), prev(nullptr), next(nullptr) {}
    };
    Node *head = nullptr, *tail = nullptr;
    int size = 0;

    Node* findNode(const string& id) const {
        for (Node* p = head; p; p = p->next)
            if (p->data.id == id) return p;
        return nullptr;
    }
public:
    ~DoublyLinkedList() { clear(); }
    DoublyLinkedList() = default;
    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    bool exists(const string& id) const { return findNode(id) != nullptr; }
    bool empty() const { return head == nullptr; }
    int count() const { return size; }
    Student* search(const string& id) {
        Node* p = findNode(id);
        return p ? &p->data : nullptr;
    }
    const Student* search(const string& id) const {
        Node* p = findNode(id);
        return p ? &p->data : nullptr;
    }

    bool addBeginning(const Student& s) {
        if (exists(s.id)) return false;
        Node* n = new Node(s);
        n->next = head;
        if (head) head->prev = n; else tail = n;
        head = n; ++size;
        return true;
    }
    bool addEnd(const Student& s) {
        if (exists(s.id)) return false;
        Node* n = new Node(s);
        n->prev = tail;
        if (tail) tail->next = n; else head = n;
        tail = n; ++size;
        return true;
    }
    bool insertAt(const Student& s, int position) {
        if (exists(s.id) || position < 1 || position > size + 1) return false;
        if (position == 1) return addBeginning(s);
        if (position == size + 1) return addEnd(s);
        Node* nextNode = head;
        for (int i = 1; i < position; ++i) nextNode = nextNode->next;
        Node* n = new Node(s);
        n->prev = nextNode->prev; n->next = nextNode;
        nextNode->prev->next = n; nextNode->prev = n;
        ++size;
        return true;
    }
    bool update(const string& id, Student& before, Student& after) {
        Student* s = search(id);
        if (!s) return false;
        before = *s;
        cout << "Leave a field blank to keep its current value.\n";
        string line;
        cout << "New name [" << s->name << "]: "; getline(cin, line);
        if (!line.empty()) s->name = line;
        cout << "New department [" << s->department << "]: "; getline(cin, line);
        if (!line.empty()) s->department = line;
        while (true) {
            cout << "New year [" << s->year << "]: "; getline(cin, line);
            if (line.empty()) break;
            stringstream in(line); int y; char extra;
            if ((in >> y) && !(in >> extra) && y > 0) { s->year = y; break; }
            cout << "Enter a positive whole number or leave blank.\n";
        }
        while (true) {
            cout << "New GPA [" << fixed << setprecision(2) << s->gpa << "]: ";
            getline(cin, line);
            if (line.empty()) break;
            stringstream in(line); double g; char extra;
            if ((in >> g) && !(in >> extra) && g >= 0 && g <= 4) { s->gpa = g; break; }
            cout << "Enter a number from 0.00 to 4.00 or leave blank.\n";
        }
        after = *s;
        return true;
    }
    bool remove(const string& id, Student& removed) {
        Node* n = findNode(id);
        if (!n) return false;
        removed = n->data;
        if (n->prev) n->prev->next = n->next; else head = n->next;
        if (n->next) n->next->prev = n->prev; else tail = n->prev;
        delete n; --size;
        return true;
    }
    void displayForward() const {
        if (empty()) { cout << "No student records found.\n"; return; }
        printHeader();
        for (Node* p = head; p; p = p->next) printStudent(p->data);
        cout << "Total students: " << size << '\n';
    }
    void displayBackward() const {
        if (empty()) { cout << "No student records found.\n"; return; }
        printHeader();
        for (Node* p = tail; p; p = p->prev) printStudent(p->data);
    }
    void clear() {
        while (head) { Node* temp = head; head = head->next; delete temp; }
        tail = nullptr; size = 0;
    }
};

// ---------- 2. Stack: successful student-operation history ----------
class HistoryStack {
    struct Node {
        string operation, id, name, description;
        Node* next;
        Node(const string& op, const string& i, const string& n, const string& d)
            : operation(op), id(i), name(n), description(d), next(nullptr) {}
    };
    Node* topNode = nullptr;
    int size = 0;
    void show(const Node* p) const {
        cout << "Operation: " << p->operation << " | ID: " << p->id
             << " | Name: " << p->name << "\nDescription: " << p->description << '\n';
    }
public:
    ~HistoryStack() { clear(); }
    HistoryStack() = default;
    HistoryStack(const HistoryStack&) = delete;
    HistoryStack& operator=(const HistoryStack&) = delete;
    bool isEmpty() const { return topNode == nullptr; }
    int count() const { return size; }
    void push(const string& op, const Student& s, const string& description) {
        Node* n = new Node(op, s.id, s.name, description);
        n->next = topNode; topNode = n; ++size;
    }
    void peek() const {
        if (isEmpty()) cout << "History stack is empty.\n";
        else show(topNode);
    }
    void pop() {
        if (isEmpty()) { cout << "History stack is empty.\n"; return; }
        Node* temp = topNode; show(temp);
        topNode = topNode->next; delete temp; --size;
        cout << "History entry removed. Student records were not changed.\n";
    }
    void display() const {
        if (isEmpty()) { cout << "No operation history.\n"; return; }
        for (Node* p = topNode; p; p = p->next) { show(p); cout << "-----------------------------\n"; }
        cout << "History entries: " << size << '\n';
    }
    void clear() {
        while (topNode) { Node* temp = topNode; topNode = topNode->next; delete temp; }
        size = 0;
    }
};

// ---------- 3. Queue: FIFO student service requests ----------
class ServiceQueue {
    struct Request {
        int requestID;
        string studentID, type, status;
    };
    struct Node {
        Request data; Node* next;
        explicit Node(const Request& r) : data(r), next(nullptr) {}
    };
    Node *frontNode = nullptr, *rearNode = nullptr;
    int size = 0, nextID = 1;
    bool validType(const string& type) const {
        return type == "REGISTRATION_LETTER" || type == "GPA_REPORT" ||
               type == "STUDENT_RECORD_REPORT";
    }
    void show(const Request& r) const {
        cout << left << setw(12) << r.requestID << setw(16) << r.studentID
             << setw(30) << r.type << r.status << '\n';
    }
public:
    ~ServiceQueue() { clear(); }
    ServiceQueue() = default;
    ServiceQueue(const ServiceQueue&) = delete;
    ServiceQueue& operator=(const ServiceQueue&) = delete;
    bool isEmpty() const { return frontNode == nullptr; }
    int count() const { return size; }
    bool enqueue(const string& studentID, const string& type, const DoublyLinkedList& students) {
        if (!students.exists(studentID)) { cout << "Student ID does not exist.\n"; return false; }
        if (!validType(type)) { cout << "Invalid request type.\n"; return false; }
        Request r{nextID++, studentID, type, "PENDING"};
        Node* n = new Node(r);
        if (rearNode) rearNode->next = n; else frontNode = n;
        rearNode = n; ++size;
        cout << "Request submitted. Request ID: " << r.requestID << '\n';
        return true;
    }
    void peek() const {
        if (isEmpty()) { cout << "Queue is empty.\n"; return; }
        cout << "Request ID  Student ID      Request Type                  Status\n";
        show(frontNode->data);
    }
    void display() const {
        if (isEmpty()) { cout << "No pending requests.\n"; return; }
        cout << "Request ID  Student ID      Request Type                  Status\n";
        for (Node* p = frontNode; p; p = p->next) show(p->data);
    }
    void dequeue() {
        if (isEmpty()) { cout << "No pending requests.\n"; return; }
        Node* temp = frontNode;
        temp->data.status = "PROCESSED";
        cout << "Processing request: "; show(temp->data);
        frontNode = frontNode->next;
        if (!frontNode) rearNode = nullptr;
        delete temp; --size;
    }
    void clear() {
        while (frontNode) { Node* temp = frontNode; frontNode = frontNode->next; delete temp; }
        rearNode = nullptr; size = 0;
    }
};

// ---------- 4. BST: indexes student IDs; records remain in the list ----------
class StudentBST {
    struct Node {
        string id; Node *left, *right;
        explicit Node(const string& value) : id(value), left(nullptr), right(nullptr) {}
    };
    Node* root = nullptr;
    Node* insertNode(Node* p, const string& id, bool& added) {
        if (!p) { added = true; return new Node(id); }
        if (id < p->id) p->left = insertNode(p->left, id, added);
        else if (id > p->id) p->right = insertNode(p->right, id, added);
        return p;
    }
    bool searchNode(Node* p, const string& id) const {
        if (!p) return false;
        if (id == p->id) return true;
        return id < p->id ? searchNode(p->left, id) : searchNode(p->right, id);
    }
    Node* minimum(Node* p) const { while (p && p->left) p = p->left; return p; }
    Node* maximum(Node* p) const { while (p && p->right) p = p->right; return p; }
    Node* deleteNode(Node* p, const string& id, bool& removed) {
        if (!p) return nullptr;
        if (id < p->id) p->left = deleteNode(p->left, id, removed);
        else if (id > p->id) p->right = deleteNode(p->right, id, removed);
        else {
            removed = true;
            if (!p->left || !p->right) {
                Node* child = p->left ? p->left : p->right;
                delete p; return child;
            }
            Node* successor = minimum(p->right);
            p->id = successor->id;
            bool ignored = false;
            p->right = deleteNode(p->right, successor->id, ignored);
        }
        return p;
    }
    int nodeCount(Node* p) const { return p ? 1 + nodeCount(p->left) + nodeCount(p->right) : 0; }
    int treeHeight(Node* p) const {
        return p ? 1 + max(treeHeight(p->left), treeHeight(p->right)) : 0;
    }
    void inorder(Node* p) const { if (p) { inorder(p->left); cout << p->id << "  "; inorder(p->right); } }
    void preorder(Node* p) const { if (p) { cout << p->id << "  "; preorder(p->left); preorder(p->right); } }
    void postorder(Node* p) const { if (p) { postorder(p->left); postorder(p->right); cout << p->id << "  "; } }
    void destroy(Node* p) { if (p) { destroy(p->left); destroy(p->right); delete p; } }
public:
    ~StudentBST() { clear(); }
    StudentBST() = default;
    StudentBST(const StudentBST&) = delete;
    StudentBST& operator=(const StudentBST&) = delete;
    bool insert(const string& id) { bool added = false; root = insertNode(root, id, added); return added; }
    bool search(const string& id) const { return searchNode(root, id); }
    bool remove(const string& id) { bool removed = false; root = deleteNode(root, id, removed); return removed; }
    void displayInorder() const {
        if (!root) { cout << "BST is empty.\n"; return; }
        cout << "Inorder: "; inorder(root); cout << '\n';
    }
    void displayPreorder() const {
        if (!root) { cout << "BST is empty.\n"; return; }
        cout << "Preorder: "; preorder(root); cout << '\n';
    }
    void displayPostorder() const {
        if (!root) { cout << "BST is empty.\n"; return; }
        cout << "Postorder: "; postorder(root); cout << '\n';
    }
    void showMinimum() const {
        Node* p = minimum(root);
        if (p) cout << "Minimum Student ID: " << p->id << '\n';
        else cout << "BST is empty.\n";
    }
    void showMaximum() const {
        Node* p = maximum(root);
        if (p) cout << "Maximum Student ID: " << p->id << '\n';
        else cout << "BST is empty.\n";
    }
    int count() const { return nodeCount(root); }
    int height() const { return treeHeight(root); }
    void clear() { destroy(root); root = nullptr; }
};

// ---------- 5. Application controller and menus ----------
class StudentManagementSystem {
    DoublyLinkedList students;
    HistoryStack history;
    ServiceQueue requests;
    StudentBST bst;

    void addStudent(int mode) {
        Student s = inputStudent();
        if (students.exists(s.id)) { cout << "Duplicate Student ID.\n"; return; }
        bool added = false;
        if (mode == 1) added = students.addBeginning(s);
        else if (mode == 2) added = students.addEnd(s);
        else {
            int position = readInt("Position (starting from 1): ");
            added = students.insertAt(s, position);
            if (!added) { cout << "Invalid position or duplicate ID.\n"; return; }
            bst.insert(s.id);
            history.push("ADD", s, "Student inserted at position " + to_string(position) + ".");
            cout << "Student added successfully.\n"; return;
        }
        if (added) {
            bst.insert(s.id);
            history.push("ADD", s, mode == 1 ? "Student added at beginning." : "Student added at end.");
            cout << "Student added successfully.\n";
        }
    }
    void searchStudent() const {
        string id = readText("Enter Student ID: ");
        const Student* s = students.search(id);
        if (!s) { cout << "Student not found.\n"; return; }
        printHeader(); printStudent(*s);
    }
    void updateStudent() {
        string id = readText("Enter Student ID to update: ");
        Student before, after;
        if (!students.update(id, before, after)) { cout << "Student not found.\n"; return; }
        history.push("UPDATE", after, "Student information updated.");
        cout << "Student updated successfully.\n";
    }
    void deleteStudent(const string& id) {
        Student removed;
        if (!students.remove(id, removed)) { cout << "Student not found.\n"; return; }
        bst.remove(id);
        history.push("DELETE", removed, "Student record deleted.");
        cout << "Student deleted successfully.\n";
    }
    void deleteStudent() { deleteStudent(readText("Enter Student ID to delete: ")); }

    void studentMenu() {
        int c;
        do {
            cout << "\n--- STUDENT RECORD MANAGEMENT ---\n"
                 << "1. Add at Beginning\n2. Add at End\n3. Insert at Position\n"
                 << "4. Display Forward\n5. Display Backward\n6. Search by ID\n"
                 << "7. Update Student\n8. Delete Student\n9. Count Students\n0. Back\n";
            c = readInt("Choice: ");
            switch (c) {
                case 1: addStudent(1); break;
                case 2: addStudent(2); break;
                case 3: addStudent(3); break;
                case 4: students.displayForward(); break;
                case 5: students.displayBackward(); break;
                case 6: searchStudent(); break;
                case 7: updateStudent(); break;
                case 8: deleteStudent(); break;
                case 9: cout << "Total students: " << students.count() << '\n'; break;
                case 0: break;
                default: cout << "Invalid choice.\n";
            }
        } while (c != 0);
    }
    void historyMenu() {
        int c;
        do {
            cout << "\n--- STUDENT OPERATION HISTORY (STACK) ---\n"
                 << "1. Display History\n2. Peek Latest\n3. Pop Latest\n"
                 << "4. Check Empty\n5. Count Entries\n0. Back\n";
            c = readInt("Choice: ");
            switch (c) {
                case 1: history.display(); break;
                case 2: history.peek(); break;
                case 3: history.pop(); break;
                case 4: cout << (history.isEmpty() ? "Stack is empty.\n" : "Stack is not empty.\n"); break;
                case 5: cout << "History entries: " << history.count() << '\n'; break;
                case 0: break;
                default: cout << "Invalid choice.\n";
            }
        } while (c != 0);
    }
    void queueMenu() {
        int c;
        do {
            cout << "\n--- STUDENT SERVICE REQUESTS (QUEUE) ---\n"
                 << "1. Submit Request\n2. Process Oldest Request\n3. View Front Request\n"
                 << "4. Display All Requests\n5. Check Empty\n6. Count Requests\n0. Back\n";
            c = readInt("Choice: ");
            switch (c) {
                case 1: {
                    string id = readText("Student ID: ");
                    cout << "1. REGISTRATION_LETTER\n2. GPA_REPORT\n3. STUDENT_RECORD_REPORT\n";
                    int type = readInt("Request type: ");
                    string name;
                    if (type == 1) name = "REGISTRATION_LETTER";
                    else if (type == 2) name = "GPA_REPORT";
                    else if (type == 3) name = "STUDENT_RECORD_REPORT";
                    else { cout << "Invalid request type.\n"; break; }
                    requests.enqueue(id, name, students);
                    break;
                }
                case 2: requests.dequeue(); break;
                case 3: requests.peek(); break;
                case 4: requests.display(); break;
                case 5: cout << (requests.isEmpty() ? "Queue is empty.\n" : "Queue is not empty.\n"); break;
                case 6: cout << "Pending requests: " << requests.count() << '\n'; break;
                case 0: break;
                default: cout << "Invalid choice.\n";
            }
        } while (c != 0);
    }
    void bstMenu() {
        int c;
        do {
            cout << "\n--- STUDENT SEARCH AND INDEXING (BST) ---\n"
                 << "1. Search Student ID\n2. Inorder Traversal\n3. Preorder Traversal\n"
                 << "4. Postorder Traversal\n5. Minimum ID\n6. Maximum ID\n"
                 << "7. Count Nodes\n8. Tree Height\n9. Delete Student by ID\n0. Back\n";
            c = readInt("Choice: ");
            switch (c) {
                case 1: {
                    string id = readText("Student ID: ");
                    if (bst.search(id)) {
                        cout << "ID found in BST. Full student record:\n";
                        const Student* s = students.search(id);
                        if (s) { printHeader(); printStudent(*s); }
                    } else cout << "Student ID not found.\n";
                    break;
                }
                case 2: bst.displayInorder(); break;
                case 3: bst.displayPreorder(); break;
                case 4: bst.displayPostorder(); break;
                case 5: bst.showMinimum(); break;
                case 6: bst.showMaximum(); break;
                case 7: cout << "BST nodes: " << bst.count() << '\n'; break;
                case 8: cout << "BST height (measured in nodes): " << bst.height() << '\n'; break;
                case 9: deleteStudent(); break; // deletes from list and BST together
                case 0: break;
                default: cout << "Invalid choice.\n";
            }
        } while (c != 0);
    }
    void statistics() const {
        cout << "\n--- SYSTEM STATISTICS ---\n"
             << "Total students: " << students.count() << '\n'
             << "History entries: " << history.count() << '\n'
             << "Pending requests: " << requests.count() << '\n'
             << "BST nodes: " << bst.count() << '\n'
             << "BST height: " << bst.height() << '\n';
    }
public:
    void run() {
        int c;
        do {
            cout << "\n========== STUDENT MANAGEMENT SYSTEM ==========\n"
                 << "1. Student Record Management\n2. Student Operation History (Stack)\n"
                 << "3. Student Service Requests (Queue)\n4. Student Search and Indexing (BST)\n"
                 << "5. Display All Student Records\n6. System Statistics\n7. Exit\n";
            c = readInt("Enter choice: ");
            switch (c) {
                case 1: studentMenu(); break;
                case 2: historyMenu(); break;
                case 3: queueMenu(); break;
                case 4: bstMenu(); break;
                case 5: students.displayForward(); break;
                case 6: statistics(); break;
                case 7: cout << "Thank you for using the system.\n"; break;
                default: cout << "Invalid choice.\n";
            }
        } while (c != 7);
    }
};

int main() {
    StudentManagementSystem system;
    system.run();
    return 0;
}
