// Author: Hatice Tuğba Bayraktar
// Date: 25.12.2026

#include "../src/Department.h"
#include "../src/Student.h"
#include "../src/Instructor.h"
#include "../src/Course.h"
#include "../src/Enrollment.h"
#include "../src/Exam.h"
#include "../src/Homework.h"
#include "../src/LetterGrading.h"
#include "../src/PassFailGrading.h"
#include "../src/Exceptions.h"
#include <iostream>
#include <string>
#include <cmath>

namespace {

int passedCount = 0;
int failedCount = 0;

void check(bool condition, const std::string& name) {
    if (condition) {
        ++passedCount;
        std::cout << "[PASS] " << name << '\n';
    } else {
        ++failedCount;
        std::cout << "[FAIL] " << name << '\n';
    }
}

template <typename ExceptionType, typename Func>
void expectThrow(Func action, const std::string& name) {
    try {
        action();
        check(false, name + " (no exception thrown)");
    } catch (const ExceptionType&) {
        check(true, name);
    } catch (const std::exception& e) {
        check(false, name + " (wrong exception: " + e.what() + ")");
    }
}

struct Fixture {
    Department dept{"Test Department"};
    Instructor* teacher;
    Student* s1;
    Student* s2;
    Student* s3;
    Student* lowCredit;
    Course* c101;
    Course* c102;

    Fixture() {
        teacher = new Instructor(2001, "Test Teacher", "teacher", "pass", "Dr.");
        s1 = new Student(1001, "Ali Kaya", "akaya", "12345");
        s2 = new Student(1002, "Ayse Demir", "ademir", "12345");
        s3 = new Student(1003, "Can Ozturk", "cozturk", "12345");
        lowCredit = new Student(1004, "Burak Celik", "bcelik", "12345", 5);
        dept.addUser(teacher);
        dept.addUser(s1);
        dept.addUser(s2);
        dept.addUser(s3);
        dept.addUser(lowCredit);

        c101 = new Course(101, "Course With Capacity Two", 4, 2, teacher, new LetterGrading());
        c101->addAssessment(new Exam("Midterm", 30, 0));
        c101->addAssessment(new Homework("Homework", 20, 10));
        c101->addAssessment(new Exam("Final", 50, 40));
        dept.addCourse(c101);

        c102 = new Course(102, "Course With Weight Ninety", 3, 10, teacher, new PassFailGrading());
        c102->addAssessment(new Exam("Midterm", 40, 0));
        c102->addAssessment(new Exam("Final", 50, 0));
        dept.addCourse(c102);
    }
};

void testSuccessfulEnrollment() {
    Fixture f;
    f.dept.enroll(f.s1, 101);
    check(f.c101->isEnrolled(1001), "Successful enrollment adds the student");
    check(f.dept.totalCredits(1001) == 4, "Total credits increase after enrollment");
}

void testDuplicateEnrollment() {
    Fixture f;
    f.dept.enroll(f.s1, 101);
    expectThrow<DuplicateEnrollmentException>([&] { f.dept.enroll(f.s1, 101); },
                                              "Second enrollment in the same course is rejected");
    check(f.c101->getEnrollments().size() == 1, "Duplicate enrollment does not change data");
}

void testCapacity() {
    Fixture f;
    f.dept.enroll(f.s1, 101);
    f.dept.enroll(f.s2, 101);
    expectThrow<CapacityException>([&] { f.dept.enroll(f.s3, 101); },
                                   "Enrollment in a full course is rejected");
    check(f.c101->getEnrollments().size() == 2, "Capacity error does not change data");
    check(!f.c101->isEnrolled(1003), "Rejected student is not enrolled");
}

void testCreditLimit() {
    Fixture f;
    f.dept.enroll(f.lowCredit, 101);
    expectThrow<CreditLimitException>([&] { f.dept.enroll(f.lowCredit, 102); },
                                      "Enrollment beyond maxCredits is rejected");
    check(f.dept.totalCredits(1004) == 4, "Credit limit error does not change total credits");
    check(!f.c102->isEnrolled(1004), "Student is not added after credit limit error");
}

void testDrop() {
    Fixture f;
    f.dept.enroll(f.s1, 101);
    f.dept.drop(f.s1, 101);
    check(!f.c101->isEnrolled(1001), "Dropped student is removed");
    check(f.dept.totalCredits(1001) == 0, "Total credits decrease after drop");
    expectThrow<NotFoundException>([&] { f.dept.drop(f.s1, 101); },
                                   "Dropping a course twice is rejected");
}

void testWeightRules() {
    Fixture f;
    expectThrow<WeightException>([&] { f.c102->startGrading(); },
                                 "Grading cannot start when total weight is 90");
    check(f.c102->getStatus() == CourseStatus::Open, "Weight error does not change status");

    Assessment* extra = new Exam("Extra", 5, 0);
    expectThrow<WeightException>([&] { f.c101->addAssessment(extra); },
                                 "Total weight cannot exceed 100");
    delete extra;
    check(f.c101->getAssessments().size() == 3, "Weight error does not add the assessment");

    f.c102->addAssessment(new Exam("Quiz", 10, 0));
    f.c102->startGrading();
    check(f.c102->getStatus() == CourseStatus::Grading, "Grading starts when total weight is exactly 100");
}

void testStatusRules() {
    Fixture f;
    f.dept.enroll(f.s1, 101);
    f.c101->startGrading();

    expectThrow<InvalidStateException>([&] { f.dept.enroll(f.s2, 101); },
                                       "Enrollment is rejected while Grading");
    expectThrow<InvalidStateException>([&] { f.dept.drop(f.s1, 101); },
                                       "Drop is rejected while Grading");

    Assessment* late = new Exam("Late", 1, 0);
    expectThrow<InvalidStateException>([&] { f.c101->addAssessment(late); },
                                       "Assessments cannot be added while Grading");
    delete late;

    GradingPolicy* newPolicy = new PassFailGrading();
    expectThrow<InvalidStateException>([&] { f.c101->setPolicy(newPolicy); },
                                       "Policy cannot be changed while Grading");
    delete newPolicy;

    f.c101->finalizeGrades();
    check(f.c101->getStatus() == CourseStatus::Finalized, "Course moves to Finalized");
    expectThrow<InvalidStateException>([&] { f.c101->startGrading(); },
                                       "Status cannot move back from Finalized");
    expectThrow<InvalidStateException>([&] { f.c101->enterScore(1001, 0, 50); },
                                       "Scores cannot be entered after Finalized");
    expectThrow<InvalidStateException>([&] { f.c101->finalizeGrades(); },
                                       "Grades cannot be finalized twice");
}

void testScoresBeforeGrading() {
    Fixture f;
    f.dept.enroll(f.s1, 101);
    expectThrow<InvalidStateException>([&] { f.c101->enterScore(1001, 0, 70); },
                                       "Scores cannot be entered while Open");
}

void testLoginAndLookup() {
    Fixture f;
    check(f.dept.login("akaya", "12345") == f.s1, "Correct login returns the user");
    expectThrow<AuthenticationException>([&] { f.dept.login("akaya", "wrong"); },
                                         "Wrong password is rejected");
    expectThrow<NotFoundException>([&] { f.dept.findCourse(999); },
                                   "Unknown course ID is rejected");
}

void testGradeListExample() {
    Fixture f;
    f.dept.enroll(f.s1, 101);
    f.dept.enroll(f.s2, 101);
    f.c101->startGrading();
    f.c101->enterScore(1001, 0, 70);
    f.c101->enterScore(1001, 1, 8);
    f.c101->enterScore(1001, 2, 60);
    f.c101->enterScore(1002, 0, 85);
    f.c101->enterScore(1002, 1, 10);
    f.c101->enterScore(1002, 2, 35);
    f.c101->finalizeGrades();

    const Enrollment* ali = f.c101->getEnrollment(1001);
    const Enrollment* ayse = f.c101->getEnrollment(1002);
    check(std::fabs(ali->getAverage() - 67.0) < 1e-9, "PDF example: average is 67.00");
    check(ali->getLetterGrade() == "DC", "PDF example: letter grade is DC");
    check(ayse->getLetterGrade() == "FF", "PDF example: failing final gives FF");
    f.c101->printGradeList();
}

}

int main() {
    std::cout << "=== Registration Module Tests ===\n";
    testSuccessfulEnrollment();
    testDuplicateEnrollment();
    testCapacity();
    testCreditLimit();
    testDrop();
    testWeightRules();
    testStatusRules();
    testScoresBeforeGrading();
    testLoginAndLookup();
    testGradeListExample();
    std::cout << "\nPassed: " << passedCount << "  Failed: " << failedCount << '\n';
    return failedCount == 0 ? 0 : 1;
}
