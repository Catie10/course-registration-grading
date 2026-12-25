// Author: Hatice Tugba Bayraktar
// Date: 25.12.2026
#ifndef COURSE_H
#define COURSE_H
#include <string>
#include <vector>
#include "CourseStatus.h"
#include "Enrollment.h"

class Instructor;
class Student;
class Assessment;
class GradingPolicy;

class Course {
private:
    int courseID;
    std::string name;
    int credits;
    int capacity;
    CourseStatus status;
    Instructor* instructor;
    std::vector<Assessment*> assessments;
    std::vector<Enrollment> enrollments;
    GradingPolicy* policy;
    double totalWeight() const;
    Enrollment* findEnrollment(int studentID);
public:
    Course(int id, const std::string& name, int credits, int capacity,
           Instructor* instructor, GradingPolicy* policy);
    ~Course();
    Course(const Course&) = delete;
    Course& operator=(const Course&) = delete;
    int getID() const;
    const std::string& getName() const;
    int getCredits() const;
    int getCapacity() const;
    CourseStatus getStatus() const;
    Instructor* getInstructor() const;
    const std::vector<Assessment*>& getAssessments() const;
    const std::vector<Enrollment>& getEnrollments() const;
    bool isEnrolled(int studentID) const;
    const Enrollment* getEnrollment(int studentID) const;
    void addAssessment(Assessment* a);
    void setPolicy(GradingPolicy* p);
    void enroll(Student* s);
    void drop(int studentID);
    void startGrading();
    void enterScore(int studentID, int index, double score);
    void finalizeGrades();
    void printGradeList() const;
    void printProperties() const;
};

#endif
