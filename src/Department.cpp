// Author: Hatice Tugba Bayraktar
// Date: 25.12.2026
#include "Department.h"
#include "Student.h"
#include "Instructor.h"
#include "Exceptions.h"
#include <iostream>
#include <iomanip>

Department::Department(const std::string& name) : name(name) {}

Department::~Department() {
    for (Course* c : courses) delete c;
    for (User* u : users) delete u;
}

const std::string& Department::getName() const { return name; }

void Department::addUser(User* u) {
    if (u == nullptr)
        throw SystemException("User cannot be null");
    if (findById(users, u->getID()) != nullptr)
        throw SystemException("A user with ID " + std::to_string(u->getID()) + " already exists");
    for (const User* existing : users)
        if (existing->getUsername() == u->getUsername())
            throw SystemException("Username '" + u->getUsername() + "' is already taken");
    users.push_back(u);
}

void Department::addCourse(Course* c) {
    if (c == nullptr)
        throw SystemException("Course cannot be null");
    if (findById(courses, c->getID()) != nullptr)
        throw SystemException("A course with ID " + std::to_string(c->getID()) + " already exists");
    courses.push_back(c);
}

User* Department::login(const std::string& user, const std::string& pass) const {
    for (User* u : users)
        if (u->checkAccount(user, pass))
            return u;
    throw AuthenticationException("Invalid username or password");
}

Course* Department::findCourse(int courseID) const {
    Course* c = findById(courses, courseID);
    if (c == nullptr)
        throw NotFoundException("Course " + std::to_string(courseID) + " not found");
    return c;
}

void Department::enroll(Student* s, int courseID) {
    Course* c = findCourse(courseID);
    if (c->getStatus() != CourseStatus::Open)
        throw InvalidStateException("Course " + std::to_string(courseID) + " is not open for enrollment");
    if (c->isEnrolled(s->getID()))
        throw DuplicateEnrollmentException("You are already enrolled in course " + std::to_string(courseID));
    int newTotal = totalCredits(s->getID()) + c->getCredits();
    if (newTotal > s->getMaxCredits())
        throw CreditLimitException("Credit limit exceeded: " + std::to_string(newTotal) + "/"
                                   + std::to_string(s->getMaxCredits()));
    c->enroll(s);
}

void Department::drop(Student* s, int courseID) {
    Course* c = findCourse(courseID);
    c->drop(s->getID());
}

int Department::totalCredits(int studentID) const {
    int total = 0;
    for (const Course* c : courses)
        if (c->isEnrolled(studentID))
            total += c->getCredits();
    return total;
}

void Department::listCourses() const {
    std::cout << '\n' << std::left
              << std::setw(6) << "ID"
              << std::setw(36) << "Name"
              << std::setw(9) << "Credits"
              << std::setw(10) << "Enrolled"
              << std::setw(22) << "Instructor"
              << "Status\n";
    for (const Course* c : courses) {
        std::string enrolled = std::to_string(c->getEnrollments().size()) + "/" + std::to_string(c->getCapacity());
        std::string instructorName = c->getInstructor() ? c->getInstructor()->getName() : "-";
        std::cout << std::setw(6) << c->getID()
                  << std::setw(36) << c->getName()
                  << std::setw(9) << c->getCredits()
                  << std::setw(10) << enrolled
                  << std::setw(22) << instructorName
                  << toString(c->getStatus()) << '\n';
    }
    std::cout << std::right;
}

const std::vector<Course*>& Department::getCourses() const { return courses; }
