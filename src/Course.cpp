// Author: Hatice Tugba Bayraktar
// Date: 25.12.2026
#include "Course.h"
#include "Student.h"
#include "Instructor.h"
#include "Assessment.h"
#include "GradingPolicy.h"
#include "Exceptions.h"
#include <iostream>
#include <iomanip>
#include <cmath>
#include <sstream>

namespace {
    const double EPS = 1e-9;
}

Course::Course(int id, const std::string& name, int credits, int capacity,
               Instructor* instructor, GradingPolicy* policy)
    : courseID(id), name(name), credits(credits), capacity(capacity),
      status(CourseStatus::Open), instructor(instructor), policy(policy) {
    if (credits <= 0)
        throw SystemException("Credits must be positive");
    if (capacity <= 0)
        throw SystemException("Capacity must be positive");
    if (policy == nullptr)
        throw SystemException("Every course must have a grading policy");
}

Course::~Course() {
    for (Assessment* a : assessments) delete a;
    delete policy;
}

int Course::getID() const { return courseID; }
const std::string& Course::getName() const { return name; }
int Course::getCredits() const { return credits; }
int Course::getCapacity() const { return capacity; }
CourseStatus Course::getStatus() const { return status; }
Instructor* Course::getInstructor() const { return instructor; }
const std::vector<Assessment*>& Course::getAssessments() const { return assessments; }
const std::vector<Enrollment>& Course::getEnrollments() const { return enrollments; }

double Course::totalWeight() const {
    double total = 0;
    for (const Assessment* a : assessments)
        total += a->getWeight();
    return total;
}

Enrollment* Course::findEnrollment(int studentID) {
    for (Enrollment& e : enrollments)
        if (e.getStudent()->getID() == studentID)
            return &e;
    return nullptr;
}

const Enrollment* Course::getEnrollment(int studentID) const {
    for (const Enrollment& e : enrollments)
        if (e.getStudent()->getID() == studentID)
            return &e;
    return nullptr;
}

bool Course::isEnrolled(int studentID) const {
    return getEnrollment(studentID) != nullptr;
}

void Course::addAssessment(Assessment* a) {
    if (a == nullptr)
        throw SystemException("Assessment cannot be null");
    if (status != CourseStatus::Open)
        throw InvalidStateException("Assessments can only be added while the course is Open");
    double newTotal = totalWeight() + a->getWeight();
    if (newTotal > 100 + EPS) {
        std::ostringstream msg;
        msg << std::fixed << std::setprecision(2)
            << "Total weight would be " << newTotal << " (maximum is 100)";
        throw WeightException(msg.str());
    }
    assessments.push_back(a);
}

void Course::setPolicy(GradingPolicy* p) {
    if (p == nullptr)
        throw SystemException("Grading policy cannot be null");
    if (status != CourseStatus::Open)
        throw InvalidStateException("Grading policy can only be changed while the course is Open");
    if (p == policy) return;
    delete policy;
    policy = p;
}

void Course::enroll(Student* s) {
    if (s == nullptr)
        throw SystemException("Student cannot be null");
    if (status != CourseStatus::Open)
        throw InvalidStateException("Course " + std::to_string(courseID) + " is not open for enrollment");
    if (isEnrolled(s->getID()))
        throw DuplicateEnrollmentException("Student " + std::to_string(s->getID())
                                           + " is already enrolled in course " + std::to_string(courseID));
    if (static_cast<int>(enrollments.size()) >= capacity)
        throw CapacityException("Course " + std::to_string(courseID) + " is full ("
                                + std::to_string(capacity) + "/" + std::to_string(capacity) + ")");
    enrollments.push_back(Enrollment(s));
}

void Course::drop(int studentID) {
    if (status != CourseStatus::Open)
        throw InvalidStateException("Students can only drop while the course is Open");
    for (size_t i = 0; i < enrollments.size(); ++i) {
        if (enrollments[i].getStudent()->getID() == studentID) {
            enrollments.erase(enrollments.begin() + i);
            return;
        }
    }
    throw NotFoundException("Student " + std::to_string(studentID)
                            + " is not enrolled in course " + std::to_string(courseID));
}

void Course::startGrading() {
    if (status != CourseStatus::Open)
        throw InvalidStateException("Grading can only start while the course is Open");
    double total = totalWeight();
    if (std::fabs(total - 100) > EPS) {
        std::ostringstream msg;
        msg << std::fixed << std::setprecision(2)
            << "Total weight is " << total << ", it must be exactly 100 to start grading";
        throw WeightException(msg.str());
    }
    for (Enrollment& e : enrollments)
        e.resizeScores(assessments.size());
    status = CourseStatus::Grading;
}

void Course::enterScore(int studentID, int index, double score) {
    if (status != CourseStatus::Grading)
        throw InvalidStateException("Scores can only be entered while the course is in Grading");
    Enrollment* e = findEnrollment(studentID);
    if (e == nullptr)
        throw NotFoundException("Student " + std::to_string(studentID)
                                + " is not enrolled in course " + std::to_string(courseID));
    if (index < 0 || index >= static_cast<int>(assessments.size()))
        throw NotFoundException("Invalid assessment number");
    assessments[index]->validateScore(score);
    e->setScore(index, score);
}

void Course::finalizeGrades() {
    if (status != CourseStatus::Grading)
        throw InvalidStateException("Grades can only be finalized while the course is in Grading");
    for (Enrollment& e : enrollments) {
        double avg = e.calculateAverage(assessments);
        bool passed = e.passedAll(assessments);
        e.setLetterGrade(policy->letterFor(avg, passed));
    }
    status = CourseStatus::Finalized;
}

void Course::printGradeList() const {
    std::cout << '\n' << courseID << ' ' << name << " (" << toString(status) << ")\n";
    std::cout << std::left << std::setw(6) << "ID" << std::setw(20) << "Name";
    for (const Assessment* a : assessments)
        std::cout << std::setw(11) << a->getName();
    std::cout << std::setw(9) << "Average" << "Grade\n";

    std::cout << std::fixed << std::setprecision(2);
    for (const Enrollment& e : enrollments) {
        std::cout << std::setw(6) << e.getStudent()->getID()
                  << std::setw(20) << e.getStudent()->getName();
        const std::vector<double>& scores = e.getScores();
        for (size_t i = 0; i < assessments.size(); ++i) {
            if (i < scores.size())
                std::cout << std::setw(11) << scores[i];
            else
                std::cout << std::setw(11) << "-";
        }
        if (status == CourseStatus::Finalized)
            std::cout << std::setw(9) << e.getAverage() << e.getLetterGrade() << '\n';
        else
            std::cout << std::setw(9) << "-" << "-\n";
    }
    if (enrollments.empty())
        std::cout << "No students enrolled.\n";
    std::cout << std::right;
}

void Course::printProperties() const {
    std::cout << '\n' << courseID << ' ' << name << '\n'
              << "  Credits: " << credits << '\n'
              << "  Enrolled: " << enrollments.size() << '/' << capacity << '\n'
              << "  Instructor: " << (instructor ? instructor->getName() : "-") << '\n'
              << "  Status: " << toString(status) << '\n'
              << "  Assessments:\n";
    std::cout << std::fixed << std::setprecision(2);
    for (size_t i = 0; i < assessments.size(); ++i)
        std::cout << "    " << i + 1 << ". " << assessments[i]->getName()
                  << " (" << assessments[i]->getWeight() << "%)\n";
    std::cout << "  Total weight: " << totalWeight() << "%\n";
}
