// Author: Alpay Berberoglu
// Date: 24.12.2026

#include "Instructor.h"
#include "Department.h"
#include "Course.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "Exceptions.h"
#include "InputHelper.h"
#include <iostream>
#include <memory>

Instructor::Instructor(int id, const std::string& name, const std::string& username,
                       const std::string& password, const std::string& title)
    : User(id, name, username, password), title(title) {}

Instructor::~Instructor() {}

const std::string& Instructor::getTitle() const { return title; }

std::string Instructor::getRole() const { return "Instructor"; }

void Instructor::printProperties() const {
    std::cout << "ID: " << userID << '\n'
              << "Name: " << title << ' ' << name << '\n'
              << "Role: " << getRole() << '\n';
}

void Instructor::showMenu(Department& dept) {
    while (true) {
        std::cout << "\nInstructor Menu\n"
                  << "1. Show my courses\n"
                  << "2. Add assessment\n"
                  << "3. Change grading policy\n"
                  << "4. Start grading\n"
                  << "5. Enter scores\n"
                  << "6. Finalize grades\n"
                  << "7. Show grade list\n"
                  << "8. Logout\n";
        int choice = InputHelper::readInt("Choose one: ");
        try {
            switch (choice) {
                case 1:
                    listMyCourses(dept);
                    break;
                case 2:
                    addAssessment(*selectCourse(dept));
                    break;
                case 3:
                    changePolicy(*selectCourse(dept));
                    break;
                case 4: {
                    Course* c = selectCourse(dept);
                    c->startGrading();
                    std::cout << "Grading started for " << c->getName() << ".\n";
                    break;
                }
                case 5:
                    enterScore(*selectCourse(dept));
                    break;
                case 6:
                    finalizeGrades(*selectCourse(dept));
                    break;
                case 7:
                    selectCourse(dept)->printGradeList();
                    break;
                case 8:
                    std::cout << "Logged out.\n";
                    return;
                default:
                    std::cout << "Invalid choice. Please choose 1-8.\n";
            }
        } catch (const SystemException& e) {
            std::cout << "Error: " << e.what() << '\n';
        }
    }
}

// An instructor may only manage his or her own courses.
Course* Instructor::selectCourse(const Department& dept) const {
    Course* c = dept.findCourse(InputHelper::readInt("Course ID: "));
    if (c->getInstructor() != this)
        throw SystemException("Course " + std::to_string(c->getID()) + " is not one of your courses");
    return c;
}

void Instructor::listMyCourses(const Department& dept) const {
    bool any = false;
    for (const Course* c : dept.getCourses()) {
        if (c->getInstructor() != this) continue;
        any = true;
        c->printProperties();
    }
    if (!any) std::cout << "You have no courses.\n";
}

void Instructor::addAssessment(Course& course) const {
    if (course.getStatus() != CourseStatus::Open)
        throw InvalidStateException("Assessments can only be added while the course is Open");
    std::cout << "1. Exam\n2. Homework\n3. Project\n";
    int type = InputHelper::readInt("Type: ");
    if (type < 1 || type > 3)
        throw SystemException("Invalid assessment type");
    std::string assessmentName = InputHelper::readLine("Name: ");
    double weight = InputHelper::readDouble("Weight (%): ");

    std::unique_ptr<Assessment> a;
    if (type == 1)
        a.reset(new Exam(assessmentName, weight, InputHelper::readDouble("Minimum score to pass: ")));
    else if (type == 2)
        a.reset(new Homework(assessmentName, weight, InputHelper::readDouble("Maximum score: ")));
    else
        a.reset(new Project(assessmentName, weight, InputHelper::readDouble("Bonus limit: ")));

    // The course takes ownership only if it accepts the assessment.
    course.addAssessment(a.get());
    a.release();
    std::cout << "Assessment added.\n";
}

void Instructor::changePolicy(Course& course) const {
    std::cout << "1. Letter grading\n2. Pass/Fail grading\n";
    int type = InputHelper::readInt("Policy: ");
    std::unique_ptr<GradingPolicy> p;
    if (type == 1)
        p.reset(new LetterGrading());
    else if (type == 2)
        p.reset(new PassFailGrading());
    else
        throw SystemException("Invalid grading policy");
    course.setPolicy(p.get());
    p.release();
    std::cout << "Grading policy changed.\n";
}

void Instructor::enterScore(Course& course) const {
    if (course.getStatus() != CourseStatus::Grading)
        throw InvalidStateException("Scores can only be entered while the course is in Grading");
    course.printGradeList();
    int studentID = InputHelper::readInt("Student ID: ");
    const std::vector<Assessment*>& assessments = course.getAssessments();
    for (std::size_t i = 0; i < assessments.size(); ++i)
        std::cout << i + 1 << ". " << assessments[i]->getName() << '\n';
    int number = InputHelper::readInt("Assessment number: ");
    double score = InputHelper::readDouble("Score: ");
    course.enterScore(studentID, number - 1, score);
    std::cout << "Score saved.\n";
}

void Instructor::finalizeGrades(Course& course) const {
    if (course.getStatus() == CourseStatus::Grading) {
        std::cout << "Scores that were not entered count as 0. This cannot be undone.\n";
        if (InputHelper::readInt("Finalize? (1 = yes, 0 = no): ") != 1) {
            std::cout << "Cancelled.\n";
            return;
        }
    }
    course.finalizeGrades();
    course.printGradeList();
}
