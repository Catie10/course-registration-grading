// Author: Hatice Tugba Bayraktar
// Date: 25.12.2026
#include "Student.h"
#include "Department.h"
#include "Course.h"
#include "Enrollment.h"
#include "Assessment.h"
#include "Exceptions.h"
#include "InputHelper.h"
#include <iostream>
#include <iomanip>
#include <algorithm>

Student::Student(int id, const std::string& name, const std::string& username,
                 const std::string& password, int maxCredits)
    : User(id, name, username, password), maxCredits(maxCredits) {}

Student::~Student() {}

int Student::getMaxCredits() const { return maxCredits; }

std::string Student::getRole() const { return "Student"; }

void Student::printProperties() const {
    std::cout << "ID: " << userID << '\n'
              << "Name: " << name << '\n'
              << "Role: " << getRole() << '\n'
              << "Max credits: " << maxCredits << '\n';
}

void Student::showMenu(Department& dept) {
    while (true) {
        std::cout << "\nStudent Menu\n"
                  << "1. List courses\n"
                  << "2. Enroll in a course\n"
                  << "3. Drop a course\n"
                  << "4. Show my courses and grades\n"
                  << "5. Logout\n";
        int choice = InputHelper::readInt("Choose one: ");
        try {
            switch (choice) {
                case 1:
                    dept.listCourses();
                    break;
                case 2: {
                    int id = InputHelper::readInt("Course ID: ");
                    dept.enroll(this, id);
                    Course* c = dept.findCourse(id);
                    std::cout << "Enrolled in " << c->getID() << ' ' << c->getName()
                              << " (" << c->getCredits() << " credits).\n";
                    std::cout << "Total credits: " << dept.totalCredits(userID)
                              << '/' << maxCredits << '\n';
                    break;
                }
                case 3: {
                    int id = InputHelper::readInt("Course ID: ");
                    dept.drop(this, id);
                    Course* c = dept.findCourse(id);
                    std::cout << "Dropped " << c->getID() << ' ' << c->getName() << ".\n";
                    std::cout << "Total credits: " << dept.totalCredits(userID)
                              << '/' << maxCredits << '\n';
                    break;
                }
                case 4:
                    showMyCourses(dept);
                    break;
                case 5:
                    std::cout << "Logged out.\n";
                    return;
                default:
                    std::cout << "Invalid choice. Please choose 1-5.\n";
            }
        } catch (const SystemException& e) {
            std::cout << "Error: " << e.what() << '\n';
        }
    }
}

void Student::showMyCourses(const Department& dept) const {
    bool any = false;
    std::cout << std::fixed << std::setprecision(2);
    for (const Course* c : dept.getCourses()) {
        const Enrollment* e = c->getEnrollment(userID);
        if (e == nullptr) continue;
        any = true;
        std::cout << '\n' << c->getID() << ' ' << c->getName()
                  << " (" << c->getCredits() << " credits, "
                  << toString(c->getStatus()) << ")\n";

        const std::vector<Assessment*>& assessments = c->getAssessments();
        const std::vector<double>& scores = e->getScores();
        if (c->getStatus() != CourseStatus::Open) {
            size_t n = std::min(assessments.size(), scores.size());
            for (size_t i = 0; i < n; ++i)
                std::cout << "  " << assessments[i]->getName() << ": " << scores[i] << '\n';
        }

        if (c->getStatus() == CourseStatus::Finalized)
            std::cout << "  Average: " << e->getAverage()
                      << "  Grade: " << e->getLetterGrade() << '\n';
        else
            std::cout << "  Grade: not finalized yet\n";
    }
    if (!any) std::cout << "You are not enrolled in any course.\n";
    std::cout << "Total credits: " << dept.totalCredits(userID) << '/' << maxCredits << '\n';
}
