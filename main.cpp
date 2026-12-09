
/*
========================================================
             STUDENT MANAGEMENT SYSTEMS
========================================================

Course       : Data Structures
Project      : Student Management System
Language     : C++

Developed By:
1. Nebiyu Daniel - Student ID: 1702475
2. Robel Getu - Student ID: 1702533

Project Overview:
This project is a menu-driven Student Management System
developed using C++ and a manually implemented Doubly
Linked List.

Main Features:
1. Insert student at beginning, end, and position.
2. Display student records forward and backward.
3. Search student by ID.
4. Update student information.
5. Delete student by ID.
6. Count total students.
7. Reject duplicate student IDs.

========================================================
*/

#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
using namespace std;

// ==========================================
// 1. STUDENT STRUCTURE 
// ==========================================

struct Student {
    string id;
    string fullName;
    string department;
    int year;
    double gpa;
};

// ==========================================
// 2. DOUBLY LINKED LIST NODE
// ==========================================

struct Node {
    Student data;
    Node* next;
    Node* prev;

    Node(Student s) {
        data = s;
        next = nullptr;
        prev = nullptr;
    }
};

// ==========================================
// 3. DOUBLY LINKED LIST CLASS
// ==========================================

class StudentList {
private:
    Node* head;
    Node* tail;
    int totalStudents;

    // Find student node by ID
    Node* findNode(string id) {
        Node* current = head;

        while (current != nullptr) {
            if (current->data.id == id) {
                return current;
            }

            current = current->next;
        }

        return nullptr;
    }

    // Check duplicate student ID
    bool isDuplicateID(string id) {
        return findNode(id) != nullptr;
    }

    // Display one student
    void displayStudent(Student s) {
        cout << left
             << setw(12) << s.id
             << setw(25) << s.fullName
             << setw(20) << s.department
             << setw(10) << s.year
             << fixed << setprecision(2)
             << s.gpa << endl;
    }

    // Display table heading
    void displayHeader() {
        cout << left
             << setw(12) << "Student ID"
             << setw(25) << "Full Name"
             << setw(20) << "Department"
             << setw(10) << "Year"
             << "GPA" << endl;

        cout << string(80, '-') << endl;
    }

public:

    // Constructor
    StudentList() {
        head = nullptr;
        tail = nullptr;
        totalStudents = 0;
    }

    // Destructor
    ~StudentList() {
        Node* current = head;

        while (current != nullptr) {
            Node* temp = current;
            current = current->next;
            delete temp;
        }

        head = nullptr;
        tail = nullptr;
        totalStudents = 0;
    }

    // ======================================
    // 4. INSERT AT BEGINNING
    // ======================================

    void insertBeginning(Student s) {

        if (isDuplicateID(s.id)) {
            cout << "\nError: Student ID already exists!\n";
            return;
        }

        Node* newNode = new Node(s);

        if (head == nullptr) {
            head = tail = newNode;
        }
        else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }

        totalStudents++;

        cout << "\nStudent added at the beginning successfully!\n";
    }

    // ======================================
    // 5. INSERT AT END
    // ======================================

    void insertEnd(Student s) {

        if (isDuplicateID(s.id)) {
            cout << "\nError: Student ID already exists!\n";
            return;
        }

        Node* newNode = new Node(s);

        if (tail == nullptr) {
            head = tail = newNode;
        }
        else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }

        totalStudents++;

        cout << "\nStudent added at the end successfully!\n";
    }

    // ======================================
    // 6. INSERT AT SPECIFIED POSITION
    // ======================================

    void insertAtPosition(Student s, int position) {

        if (isDuplicateID(s.id)) {
            cout << "\nError: Student ID already exists!\n";
            return;
        }

        if (position < 1 || position > totalStudents + 1) {
            cout << "\nInvalid position!\n";
            return;
        }

        if (position == 1) {
            insertBeginning(s);
            return;
        }

        if (position == totalStudents + 1) {
            insertEnd(s);
            return;
        }

        Node* newNode = new Node(s);
        Node* current = head;

        for (int i = 1; i < position; i++) {
            current = current->next;
        }

        newNode->next = current;
        newNode->prev = current->prev;

        current->prev->next = newNode;
        current->prev = newNode;

        totalStudents++;

        cout << "\nStudent inserted successfully at position "
             << position << "!\n";
    }

    // ======================================
    // 7. DISPLAY FORWARD
    // ======================================

    void displayForward() {

        if (head == nullptr) {
            cout << "\nStudent list is empty!\n";
            return;
        }

        cout << "\n========== STUDENT RECORDS ==========\n";
        displayHeader();

        Node* current = head;

        while (current != nullptr) {
            displayStudent(current->data);
            current = current->next;
        }

        cout << "\nTotal Students: " << totalStudents << endl;
    }

    // ======================================
    // 8. DISPLAY BACKWARD
    // ======================================

    void displayBackward() {

        if (tail == nullptr) {
            cout << "\nStudent list is empty!\n";
            return;
        }

        cout << "\n======= STUDENT RECORDS (REVERSE) =======\n";
        displayHeader();

        Node* current = tail;

        while (current != nullptr) {
            displayStudent(current->data);
            current = current->prev;
        }
    }

    // ======================================
    // 9. SEARCH STUDENT
    // ======================================

    void searchStudent(string id) {

        Node* result = findNode(id);

        if (result == nullptr) {
            cout << "\nStudent with ID " << id
                 << " was not found!\n";
            return;
        }

        cout << "\nStudent found successfully!\n";
        displayHeader();
        displayStudent(result->data);
    }

    // ======================================
    // 10. UPDATE STUDENT
    // ======================================

    void updateStudent(string id) {

        Node* current = findNode(id);

        if (current == nullptr) {
            cout << "\nStudent not found!\n";
            return;
        }

        cout << "\nEnter new information:\n";

        cout << "Full Name: ";
        getline(cin, current->data.fullName);

        cout << "Department: ";
        getline(cin, current->data.department);

        cout << "Year of Study: ";
        cin >> current->data.year;

        cout << "GPA: ";
        cin >> current->data.gpa;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "\nStudent information updated successfully!\n";
    }

    // ======================================
    // 11. DELETE STUDENT
    // ======================================

    void deleteStudent(string id) {

        Node* current = findNode(id);

        if (current == nullptr) {
            cout << "\nStudent not found!\n";
            return;
        }

        // Only one node
        if (head == tail) {
            head = nullptr;
            tail = nullptr;
        }

        // Delete first node
        else if (current == head) {
            head = head->next;
            head->prev = nullptr;
        }

        // Delete last node
        else if (current == tail) {
            tail = tail->prev;
            tail->next = nullptr;
        }

        // Delete middle node
        else {
            current->prev->next = current->next;
            current->next->prev = current->prev;
        }

        delete current;
        totalStudents--;

        cout << "\nStudent deleted successfully!\n";
    }

    // ======================================
    // 12. COUNT STUDENTS
    // ======================================

    int countStudents() {
        return totalStudents;
    }

};

// ==========================================
// 13. INPUT STUDENT INFORMATION
// ==========================================

Student inputStudent() {

    Student s;

    cout << "\nEnter Student ID: ";
    getline(cin, s.id);

    cout << "Enter Full Name: ";
    getline(cin, s.fullName);

    cout << "Enter Department: ";
    getline(cin, s.department);

    cout << "Enter Year of Study: ";
    cin >> s.year;

    cout << "Enter GPA: ";
    cin >> s.gpa;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    return s;
}

// ==========================================
// 14. MAIN MENU
// ==========================================

int main() {

    StudentList students;

    int choice;
    string id;

    do {

        cout << "\n";
        cout << "========================================\n";
        cout << "       STUDENT MANAGEMENT SYSTEM\n";
        cout << "========================================\n";

        cout << "1. Add Student at Beginning\n";
        cout << "2. Add Student at End\n";
        cout << "3. Insert Student at Position\n";
        cout << "4. Display Students Forward\n";
        cout << "5. Display Students Backward\n";
        cout << "6. Search Student by ID\n";
        cout << "7. Update Student Information\n";
        cout << "8. Delete Student by ID\n";
        cout << "9. Count Total Students\n";
        cout << "0. Exit\n";

        cout << "========================================\n";
        cout << "Enter your choice: ";

        cin >> choice;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {

            case 1: {
                Student s = inputStudent();
                students.insertBeginning(s);
                break;
            }

            case 2: {
                Student s = inputStudent();
                students.insertEnd(s);
                break;
            }

            case 3: {
                Student s = inputStudent();

                int position;

                cout << "Enter position: ";
                cin >> position;

                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                students.insertAtPosition(s, position);
                break;
            }

            case 4:
                students.displayForward();
                break;

            case 5:
                students.displayBackward();
                break;

            case 6:
                cout << "Enter Student ID: ";
                getline(cin, id);

                students.searchStudent(id);
                break;

            case 7:
                cout << "Enter Student ID to update: ";
                getline(cin, id);

                students.updateStudent(id);
                break;

            case 8:
                cout << "Enter Student ID to delete: ";
                getline(cin, id);

                students.deleteStudent(id);
                break;

            case 9:
                cout << "\nTotal Students: "
                     << students.countStudents() << endl;
                break;

            case 0:
                cout << "\nThank you for using the system!\n";
                break;

            default:
                cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
