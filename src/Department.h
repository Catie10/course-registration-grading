// Author: Hatice Tugba Bayraktar
// Date: 25.12.2026
#ifndef DEPARTMENT_H
#define DEPARTMENT_H
#include <string>
#include <vector>
#include "User.h"
#include "Course.h"

class Student;
class Instructor;

class Department {
private:
    std::string name;
    std::vector<User*> users;
    std::vector<Course*> courses;
    template <typename T>
    static T* findById(const std::vector<T*>& items, int id) {
        for (T* item : items)
            if (item->getID() == id) return item;
        return nullptr;
    }
public:
    explicit Department(const std::string& name);
    ~Department();
    Department(const Department&) = delete;
    Department& operator=(const Department&) = delete;
    const std::string& getName() const;
    void addUser(User* u);
    void addCourse(Course* c);
    User* login(const std::string& user, const std::string& pass) const;
    Course* findCourse(int courseID) const;
    void enroll(Student* s, int courseID);
    void drop(Student* s, int courseID);
    int totalCredits(int studentID) const;
    void listCourses() const;
    const std::vector<Course*>& getCourses() const;
};

#endif
