#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <set>
#include <list>
#include <queue>
#include <stack>
#include <fstream>
#include <algorithm>
#include <sstream>
using namespace std;

// ---------------- Linked List for Grades ----------------
struct GradeNode {
    string courseName;
    char grade;
    GradeNode* next;
    GradeNode(string c, char g) : courseName(c), grade(g), next(nullptr) {}
};

// ---------------- Binary Tree for Department Hierarchy ----------------
struct TreeNode {
    string name;
    vector<TreeNode*> children;
    TreeNode(string n) : name(n) {}
};

void displayHierarchy(TreeNode* node, int level = 0) {
    if (!node) return;
    for (int i = 0; i < level; i++) cout << "  ";
    cout << "- " << node->name << endl;
    for (auto child : node->children)
        displayHierarchy(child, level + 1);
}

// ---------------- Graph for Course Prerequisites ----------------
class CourseGraph {
    unordered_map<string, vector<string>> adj;
public:
    void addEdge(string course, string prereq) {
        adj[prereq].push_back(course);
    }

    void showGraph() {
        cout << "\n--- Course Prerequisites ---\n";
        for (auto &pair : adj) {
            cout << pair.first << " -> ";
            for (auto &c : pair.second)
                cout << c << " ";
            cout << endl;
        }
    }

    void dfs(string course, set<string>& visited) {
        visited.insert(course);
        for (auto &n : adj[course]) {
            if (!visited.count(n))
                dfs(n, visited);
        }
    }

    void showAllDependents(string prereq) {
        cout << "\nCourses depending on " << prereq << ":\n";
        set<string> visited;
        dfs(prereq, visited);
        for (auto &c : visited)
            if (c != prereq) cout << "-> " << c << endl;
        if (visited.size() == 1) cout << "None.\n";
    }
};

// ---------------- Course Class ----------------
class Course {
public:
    string code;
    string name;
    int credits;
    int capacity;
    int enrolledCount;
    priority_queue<pair<int, string>> waitlist;

    Course(string c, string n, int cr, int cap)
        : code(c), name(n), credits(cr), capacity(cap), enrolledCount(0) {}

    bool isFull() const { return enrolledCount >= capacity; }
};

// ---------------- Student Class ----------------
class Student {
public:
    int rollNo;
    string name, email, dept;
    bool feesPaid;
    GradeNode* gradeList;

    Student() {} // Added default constructor

    Student(int r, string n, string e, string d)
        : rollNo(r), name(n), email(e), dept(d), feesPaid(false), gradeList(nullptr) {}

    void addGrade(string course, char grade) {
        GradeNode* node = new GradeNode(course, grade);
        node->next = gradeList;
        gradeList = node;
    }

    void showGrades() {
        GradeNode* temp = gradeList;
        cout << "\nGrades for " << name << ":\n";
        if (!temp) cout << "No grades yet.\n";
        while (temp) {
            cout << temp->courseName << " : " << temp->grade << endl;
            temp = temp->next;
        }
    }
};

// ---------------- University System ----------------
class UniversitySystem {
    map<int, Student*> students;
    vector<Course> courses;
    queue<string> enrollments;
    stack<string> payments;
    set<int> rollCheck;
    unordered_map<string, list<int>> deptStudents;
    unordered_map<int, string> rollToEmail;
    TreeNode* universityTree;
    CourseGraph prereqGraph;
    map<string, vector<string>> studyMaterials;

public:
    UniversitySystem() {
        universityTree = new TreeNode("University");
        TreeNode* cs = new TreeNode("Computer Science");
        TreeNode* ee = new TreeNode("Electrical");
        TreeNode* me = new TreeNode("Mechanical");
        universityTree->children = {cs, ee, me};
        cs->children.push_back(new TreeNode("Data Structures"));
        cs->children.push_back(new TreeNode("Algorithms"));
        ee->children.push_back(new TreeNode("Circuits"));
        me->children.push_back(new TreeNode("Thermodynamics"));

        prereqGraph.addEdge("Algorithms", "Data Structures");
        prereqGraph.addEdge("DBMS", "Data Structures");
        prereqGraph.addEdge("MachineLearning", "Algorithms");

        // Add sample study materials
        studyMaterials["DataStructures"] = {
            "DS_Notes.pdf", "DS_PreviousYear_QP.pdf"
        };
        studyMaterials["Algorithms"] = {
            "Algo_Notes.pdf", "Algo_QP.pdf"
        };
        studyMaterials["DBMS"] = {
            "DBMS_Notes.pdf", "DBMS_QP.pdf"
        };
    }

    void addCourse(string code, string name, int credits, int capacity) {
        courses.push_back(Course(code, name, credits, capacity));
    }

    void registerStudent(int rollNo, string name, string email, string dept) {
        if (rollCheck.count(rollNo)) {
            cout << "Roll number already exists!\n";
            return;
        }
        Student* s = new Student(rollNo, name, email, dept);
        students[rollNo] = s;
        rollCheck.insert(rollNo);
        deptStudents[dept].push_back(rollNo);
        rollToEmail[rollNo] = email;
        cout << "Student " << name << " registered successfully.\n";
    }

    void enrollCourse(int rollNo, string courseCode) {
        if (students.find(rollNo) == students.end()) {
            cout << "Student not found!\n";
            return;
        }
        for (auto &c : courses) {
            if (c.code == courseCode) {
                if (c.isFull()) {
                    cout << "Course full, added to waitlist.\n";
                    c.waitlist.push({students[rollNo]->rollNo, students[rollNo]->name});
                } else {
                    c.enrolledCount++;
                    enrollments.push(students[rollNo]->name + " enrolled in " + c.name);
                    cout << "Enrolled in " << c.name << endl;
                }
                return;
            }
        }
        cout << "Course not found!\n";
    }

    void payFees(int rollNo) {
        if (students.find(rollNo) == students.end()) {
            cout << "Student not found!\n";
            return;
        }
        students[rollNo]->feesPaid = true;
        payments.push("Roll " + to_string(rollNo) + " paid fees");
        cout << "Fees paid successfully.\n";
    }

    void assignGrade(int rollNo, string course, char grade) {
        if (students.find(rollNo) == students.end()) {
            cout << "Student not found!\n";
            return;
        }
        students[rollNo]->addGrade(course, grade);
        cout << "Grade added successfully.\n";
    }

    void showStudent(int rollNo) {
        if (students.find(rollNo) == students.end()) {
            cout << "Student not found!\n";
            return;
        }
        Student* s = students[rollNo];
        cout << "\n--- Student Details ---\n";
        cout << "Roll No: " << s->rollNo << "\nName: " << s->name
             << "\nEmail: " << s->email << "\nDept: " << s->dept
             << "\nFees: " << (s->feesPaid ? "Paid" : "Not Paid") << "\n";
        s->showGrades();
    }

    void showHierarchy() { displayHierarchy(universityTree); }
    void showGraph() { prereqGraph.showGraph(); }

    void findDependentCourses(string course) {
        prereqGraph.showAllDependents(course);
    }

    void showStudyMaterial(string subject) {
        if (studyMaterials.find(subject) == studyMaterials.end()) {
            cout << "No study materials found for this subject.\n";
            return;
        }
        cout << "\nStudy Materials for " << subject << ":\n";
        for (auto &item : studyMaterials[subject])
            cout << "- " << item << endl;
    }

    // New Feature: Upload Study Material
    void uploadStudyMaterial(string subject) {
        cin.ignore();
        cout << "Enter file/resource name to add (type END to stop):\n";
        string file;
        while (true) {
            getline(cin, file);
            if (file == "END") break;
            studyMaterials[subject].push_back(file);
        }
        cout << "Materials added for " << subject << ".\n";
    }

    // -------- FILE HANDLING --------
    void saveData() {
        ofstream fout("students.txt");
        for (auto &p : students)
            fout << p.second->rollNo << "," << p.second->name << "," << p.second->email
                 << "," << p.second->dept << "," << p.second->feesPaid << endl;
        fout.close();
        cout << "Data saved to students.txt\n";
    }

    void loadData() {
        ifstream fin("students.txt");
        if (!fin) {
            cout << "No saved data found.\n";
            return;
        }
        string line;
        while (getline(fin, line)) {
            stringstream ss(line);
            string rollStr, name, email, dept, feesStr;

            getline(ss, rollStr, ',');
            getline(ss, name, ',');
            getline(ss, email, ',');
            getline(ss, dept, ',');
            getline(ss, feesStr, ',');

            int r = stoi(rollStr);
            bool f = (feesStr == "1" || feesStr == "true");

            Student* s = new Student(r, name, email, dept);
            s->feesPaid = f;

            students[r] = s;
            rollCheck.insert(r);
            deptStudents[dept].push_back(r);
            rollToEmail[r] = email;
        }
        fin.close();
        cout << "Data loaded successfully.\n";
    }
};

// ---------------- MAIN ----------------
int main() {
    UniversitySystem uni;
    uni.loadData(); // Auto-load data on start

    uni.addCourse("CS101", "DataStructures", 4, 2);
    uni.addCourse("CS102", "Algorithms", 3, 2);
    uni.addCourse("CS103", "DBMS", 3, 2);
    uni.addCourse("CS104", "MachineLearning", 3, 2);

    int choice, rollNo;
    string name, email, dept, code;
    char grade;

    do {
        cout << "\n====== UNIVERSITY SYSTEM ======\n";
        cout << "1.Register Student\n2.Enroll Course\n3.Pay Fees\n4.Assign Grade\n";
        cout << "5.View Student\n6.Show Hierarchy\n7.Show Graph\n8.Dependent Courses\n";
        cout << "9.Show Study Material\n10.Upload Study Material\n0.Exit\nEnter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Roll: "; cin >> rollNo;
                cout << "Name: "; cin.ignore(); getline(cin, name);
                cout << "Email: "; getline(cin, email);
                cout << "Dept: "; getline(cin, dept);
                uni.registerStudent(rollNo, name, email, dept);
                break;
            case 2:
                cout << "Roll: "; cin >> rollNo;
                cout << "Course Code: "; cin >> code;
                uni.enrollCourse(rollNo, code);
                break;
            case 3:
                cout << "Roll: "; cin >> rollNo;
                uni.payFees(rollNo);
                break;
            case 4:
                cout << "Roll: "; cin >> rollNo;
                cout << "Course: "; cin >> code;
                cout << "Grade: "; cin >> grade;
                uni.assignGrade(rollNo, code, grade);
                break;
            case 5:
                cout << "Roll: "; cin >> rollNo;
                uni.showStudent(rollNo);
                break;
            case 6:
                uni.showHierarchy();
                break;
            case 7:
                uni.showGraph();
                break;
            case 8:
                cout << "Enter course: "; cin >> code;
                uni.findDependentCourses(code);
                break;
            case 9:
                cout << "Enter subject: "; cin >> code;
                uni.showStudyMaterial(code);
                break;
            case 10:
                cout << "Enter subject: "; cin >> code;
                uni.uploadStudyMaterial(code);
                break;
            case 0:
                uni.saveData(); // Auto-save on exit
                cout << "Exiting program...\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 0);

    return 0;
}