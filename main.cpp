#include <iostream>
#include <string>
#include "include/enrollment.h"

int main() {
    EnrollmentSystem system;
    int choice;

    while (true) {
        std::cout << "\n===== University Registration System =====\n";
        std::cout << "1. Add Student\n";
        std::cout << "2. Add Course\n";
        std::cout << "3. Enroll Student\n";
        std::cout << "4. Drop Student\n";
        std::cout << "5. View Student\n";
        std::cout << "6. View Course\n";
        std::cout << "7. List All Courses\n";
        std::cout << "8. Exit\n";
        std::cout << "Enter your choice: ";
        std::cin >> choice;

        if (choice == 8) break;

        if (choice == 1) {
            int id; std::string name;
            std::cout << "Enter student ID and name: ";
            std::cin >> id >> name;
            system.addStudent(id, name);
        }
        else if (choice == 2) {
            std::string code, name; int cap;
            std::cout << "Enter course code, name, capacity: ";
            std::cin >> code >> name >> cap;
            system.addCourse(code, name, cap);
        }
        else if (choice == 3) {
            int id; std::string code;
            std::cout << "Enter student ID and course code: ";
            std::cin >> id >> code;
            system.enrollStudent(id, code);
        }
        else if (choice == 4) {
            int id; std::string code;
            std::cout << "Enter student ID and course code: ";
            std::cin >> id >> code;
            system.dropStudent(id, code);
        }
        else if (choice == 5) {
            int id; std::cout << "Enter student ID: "; std::cin >> id;
            system.viewStudent(id);
        }
        else if (choice == 6) {
            std::string code; std::cout << "Enter course code: "; std::cin >> code;
            system.viewCourse(code);
        }
        else if (choice == 7) {
            system.listAllCourses();
        }
        else {
            std::cout << "Invalid choice!\n";
        }
    }

    return 0;
}
