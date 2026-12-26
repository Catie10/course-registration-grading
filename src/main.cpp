// Author: Hatice Tugba Bayraktar
// Date: 25.12.2026
#include "Department.h"
#include "Student.h"
#include "Instructor.h"
#include "Course.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "MainMenu.h"
#include <iostream>
#include <exception>

namespace {

void createSampleData(Department& dept) {
    Instructor* yilmaz = new Instructor(2001, "Mehmet Yilmaz", "myilmaz", "12345", "Dr.");
    Instructor* arslan = new Instructor(2002, "Zeynep Arslan", "zarslan", "12345", "Prof. Dr.");
    dept.addUser(yilmaz);
    dept.addUser(arslan);

    Student* ali = new Student(1001, "Ali Kaya", "akaya", "12345");
    Student* ayse = new Student(1002, "Ayse Demir", "ademir", "12345");
    Student* can = new Student(1003, "Can Ozturk", "cozturk", "12345");
    Student* elif = new Student(1004, "Elif Sahin", "esahin", "12345");
    Student* burak = new Student(1005, "Burak Celik", "bcelik", "12345", 8);
    dept.addUser(ali);
    dept.addUser(ayse);
    dept.addUser(can);
    dept.addUser(elif);
    dept.addUser(burak);

    Course* oop = new Course(101, "Object Oriented Programming I", 4, 40, yilmaz, new LetterGrading());
    oop->addAssessment(new Exam("Midterm", 30, 0));
    oop->addAssessment(new Homework("Homework", 20, 10));
    oop->addAssessment(new Exam("Final", 50, 40));
    dept.addCourse(oop);

    Course* ds = new Course(102, "Data Structures", 4, 2, yilmaz, new LetterGrading());
    ds->addAssessment(new Exam("Midterm", 30, 0));
    ds->addAssessment(new Project("Project", 30, 10));
    ds->addAssessment(new Exam("Final", 40, 35));
    dept.addCourse(ds);

    Course* seminar = new Course(201, "Software Engineering Seminar", 2, 30, arslan, new PassFailGrading());
    seminar->addAssessment(new Homework("Report 1", 25, 10));
    seminar->addAssessment(new Homework("Report 2", 25, 10));
    seminar->addAssessment(new Project("Presentation", 50, 10));
    dept.addCourse(seminar);

    Course* discrete = new Course(202, "Discrete Mathematics", 6, 30, arslan, new LetterGrading());
    discrete->addAssessment(new Exam("Midterm", 40, 0));
    discrete->addAssessment(new Homework("Homework", 20, 20));
    discrete->addAssessment(new Exam("Quiz", 10, 0));
    dept.addCourse(discrete);

    dept.enroll(ali, 101);
    dept.enroll(ayse, 101);
    dept.enroll(can, 101);
    dept.enroll(ali, 102);
    dept.enroll(ayse, 102);
    dept.enroll(can, 201);
    dept.enroll(elif, 201);
    dept.enroll(elif, 202);
    dept.enroll(burak, 202);

    oop->startGrading();
    oop->enterScore(1001, 0, 70);
    oop->enterScore(1001, 1, 8);
    oop->enterScore(1001, 2, 60);
    oop->enterScore(1002, 0, 85);
    oop->enterScore(1002, 1, 10);
    oop->enterScore(1002, 2, 35);
    oop->enterScore(1003, 0, 90);
    oop->enterScore(1003, 1, 9);
    oop->enterScore(1003, 2, 85);
    oop->finalizeGrades();
}

}

int main() {
    try {
        Department dept("Software Engineering");
        createSampleData(dept);
        MainMenu menu(dept);
        menu.run();
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
