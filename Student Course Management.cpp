#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <set>
using namespace std;
class Person {
protected:
    string name;
public:
    Person(string n) : name(n) {}
};
class Student : public Person {
private:
    int id;
    double gpa;
    set<string> courses; // لمنع تكرار الكورسات
public:
    Student(int i, string n, double g) : Person(n),id(i),gpa(g) {}
    int getId() const { return id; }
    double getGpa() const { return gpa; }
    string getName() const { return name; }
    void enroll(string courseName) {
        courses.insert(courseName);
    }
    void showCourses() const {
        if (courses.empty()) {
            cout << "No courses enrolled.";
        }
        else {
            for (const auto& c : courses) cout << "[" << c << "] ";   }
    }
    void display() const {
        cout << "ID: " << id << " | Name: " << name << " | GPA: " << gpa;
    }
};
class ManagementSystem {
private:
    vector<Student> students; 
public:
    void addStudent() {
        int id; string name; double gpa;
        cout << "Enter Student ID: "; cin >> id;
        for (const auto& s : students) {
            if (s.getId() == id) {
                cout << "Error: ID already exists!\n";
                return;
            }
        }
        cout << "Enter Name: "; cin.ignore(); getline(cin, name);
        cout << "Enter GPA (0.0 - 4.0): "; cin >> gpa;
        if (gpa < 0.0 || gpa > 4.0) {
            cout << "Invalid GPA!\n";
            return;
        }
        students.push_back(Student(id, name, gpa));
        cout << "Student added successfully.\n";
    }
    void removeStudent() {
        int id; cout << "Enter ID to remove: "; cin >> id;
        auto it = remove_if(students.begin(), students.end(), [id](const Student& s) {
            return s.getId() == id;
            });

        if (it != students.end()) {
            students.erase(it, students.end());
            cout << "Student removed.\n";
        }
        else cout << "Not found.\n";
    }
    void searchStudent() {
        int id; cout << "Enter ID to search: "; cin >> id;
        for (const auto& s : students) {
            if (s.getId() == id) {
                s.display();
                return;
            }
        }
        cout << "Student not found.\n";
    }
    void displayAll() {
        for (const auto& s : students) {
            s.display();
            cout << endl;
        }
    }
    void enrollInCourse() {
        int id; string cName;
        cout << "Enter Student ID: "; cin >> id;
        for (auto& s : students) {
            if (s.getId() == id) {
                cout << "Enter Course Name: "; cin >> cName;
                s.enroll(cName);
                cout << "Enrolled successfully.\n";
                return;
            }
        }
        cout << "Student not found.\n";
    }
    void showStudentCourses() {
        int id; cout << "Enter Student ID: "; cin >> id;
        for (const auto& s : students) {
            if (s.getId() == id) {
                s.showCourses();
                return;
            }
        }
        cout << "Student not found.\n";
    }
    void sortByGpa() {
        sort(students.begin(), students.end(), [](const Student& a, const Student& b) {
            return a.getGpa() > b.getGpa();
            });
        cout << "Students sorted by GPA (Highest first).\n";
    }
};
int main() {
    ManagementSystem sys;
    int choice;
    do {
        cout << "\n--- Student Management Menu ---\n";
        cout << "1. Add Student\n2. Remove Student\n3. Search\n4. Display All\n5. Enroll Course\n6. Show Courses\n7. Sort by GPA\n8. Exit\nChoice: ";
        cin >> choice;
        switch (choice) {
        case 1: sys.addStudent(); break;
        case 2: sys.removeStudent(); break;
        case 3: sys.searchStudent(); break;
        case 4: sys.displayAll(); break;
        case 5: sys.enrollInCourse(); break;
        case 6: sys.showStudentCourses(); break;
        case 7: sys.sortByGpa(); break;
        }
    } while (choice != 8);
    return 0;
}