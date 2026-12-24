// Author: Alpay Berberoglu
// Date: 24.12.2026

#ifndef INSTRUCTOR_H
#define INSTRUCTOR_H
#include "User.h"

class Course;

class Instructor : public User {
private:
    std::string title;
    Course* selectCourse(const Department& dept) const;
    void listMyCourses(const Department& dept) const;
    void addAssessment(Course& course) const;
    void changePolicy(Course& course) const;
    void enterScore(Course& course) const;
    void finalizeGrades(Course& course) const;
public:
    Instructor(int id, const std::string& name, const std::string& username,
               const std::string& password, const std::string& title);
    ~Instructor() override;
    const std::string& getTitle() const;
    std::string getRole() const override;
    void showMenu(Department& dept) override;
    void printProperties() const override;
};

#endif
