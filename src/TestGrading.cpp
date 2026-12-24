// Author: Alpay Berberoglu
// Date: 24.12.2026

// Test program for the grading classes. Build it with the "TestGrading" target.
#include "Course.h"
#include "Student.h"
#include "Instructor.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "Exceptions.h"
#include <cmath>
#include <iostream>
#include <string>

namespace {
int failures = 0;

void check(const std::string& name, bool ok) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
    if (!ok) ++failures;
}

bool near(double a, double b) { return std::fabs(a - b) < 1e-9; }

bool rejects(const Assessment& a, double score) {
    try {
        a.validateScore(score);
    } catch (const InvalidScoreException&) {
        return true;
    }
    return false;
}

void testAssessments() {
    Exam exam("Final", 50, 40);
    Homework homework("Homework", 20, 10);
    Project project("Project", 30, 10);

    check("Exam contribution", near(exam.contribution(60), 30));
    check("Exam rejects 101 and -1", rejects(exam, 101) && rejects(exam, -1));
    check("Exam passes at the minimum score", exam.isPassing(40) && !exam.isPassing(39.99));
    check("Homework contribution", near(homework.contribution(8), 16));
    check("Homework rejects 11 out of 10", rejects(homework, 11) && !rejects(homework, 10));
    check("Project accepts the bonus limit", !rejects(project, 110) && rejects(project, 110.5));

    bool thrown = false;
    try {
        Exam invalid("Invalid", 0, 0);
    } catch (const WeightException&) {
        thrown = true;
    }
    check("Zero weight is rejected", thrown);
}

void testPolicies() {
    LetterGrading letter;
    check("LetterGrading limits",
          letter.letterFor(90, true) == "AA" && letter.letterFor(89.99, true) == "BA" &&
          letter.letterFor(85, true) == "BA" && letter.letterFor(80, true) == "BB" &&
          letter.letterFor(75, true) == "CB" && letter.letterFor(70, true) == "CC" &&
          letter.letterFor(65, true) == "DC" && letter.letterFor(60, true) == "DD" &&
          letter.letterFor(50, true) == "FD" && letter.letterFor(49.99, true) == "FF");
    check("LetterGrading gives FF if not passed", letter.letterFor(95, false) == "FF");

    PassFailGrading passFail;
    check("PassFailGrading",
          passFail.letterFor(60, true) == "YT" && passFail.letterFor(59.99, true) == "YZ" &&
          passFail.letterFor(95, false) == "YZ");
}

// The example in the project document, followed by the bonus cap.
void testCourse() {
    Instructor instructor(1, "Test Instructor", "t", "t", "Dr.");
    Student ali(10, "Ali", "a", "a");
    Student ayse(11, "Ayse", "b", "b");
    Course course(100, "Test", 4, 10, &instructor, new LetterGrading());
    course.addAssessment(new Exam("Midterm", 30, 0));
    course.addAssessment(new Homework("Homework", 20, 10));
    course.addAssessment(new Exam("Final", 50, 40));
    course.enroll(&ali);
    course.enroll(&ayse);
    course.startGrading();
    course.enterScore(10, 0, 70);
    course.enterScore(10, 1, 8);
    course.enterScore(10, 2, 60);
    course.enterScore(11, 0, 85);
    course.enterScore(11, 1, 10);
    course.enterScore(11, 2, 35);
    course.finalizeGrades();
    const Enrollment* first = course.getEnrollment(10);
    const Enrollment* second = course.getEnrollment(11);
    check("70, 8, 60 gives 67.00 DC", near(first->getAverage(), 67) && first->getLetterGrade() == "DC");
    check("Final below 40 gives FF", near(second->getAverage(), 63) && second->getLetterGrade() == "FF");

    Course bonus(101, "Bonus", 4, 10, &instructor, new LetterGrading());
    bonus.addAssessment(new Project("Project", 100, 10));
    bonus.enroll(&ali);
    bonus.startGrading();
    bonus.enterScore(10, 0, 110);
    bonus.finalizeGrades();
    check("Average is capped at 100", near(bonus.getEnrollment(10)->getAverage(), 100));
}
}

int main() {
    testAssessments();
    testPolicies();
    testCourse();
    std::cout << (failures == 0 ? "All tests passed.\n" : "Some tests failed.\n");
    return failures == 0 ? 0 : 1;
}
