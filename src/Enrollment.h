// Author: Alpay Berberoglu
// Date: 24.12.2026

#ifndef ENROLLMENT_H
#define ENROLLMENT_H
#include <cstddef>
#include <string>
#include <vector>

class Student;
class Assessment;

// Registration of one student in a course, with scores and final result.
class Enrollment {
private:
    Student* student;
    std::vector<double> scores;
    double average;
    std::string letterGrade;
public:
    explicit Enrollment(Student* student);
    Student* getStudent() const;
    void setScore(int index, double score);
    void resizeScores(std::size_t count);
    double calculateAverage(const std::vector<Assessment*>& assessments);
    bool passedAll(const std::vector<Assessment*>& assessments) const;
    void setLetterGrade(const std::string& grade);
    double getAverage() const;
    const std::string& getLetterGrade() const;
    const std::vector<double>& getScores() const;
};

#endif
