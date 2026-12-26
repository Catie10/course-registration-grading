// Author: Hatice Tugba Bayraktar
// Date: 25.12.2026
#ifndef STUDENT_H
#define STUDENT_H
#include "User.h"

class Student : public User {
private:
    int maxCredits;
    void showMyCourses(const Department& dept) const;
public:
    Student(int id, const std::string& name, const std::string& username,
            const std::string& password, int maxCredits = 30);
    ~Student() override;
    int getMaxCredits() const;
    std::string getRole() const override;
    void showMenu(Department& dept) override;
    void printProperties() const override;
};

#endif
