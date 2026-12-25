// Author: Alpay Berberoglu
// Date: 24.12.2026

#include "Enrollment.h"
#include "Assessment.h"
#include "Exceptions.h"
#include <cmath>

Enrollment::Enrollment(Student* student) : student(student), average(0), letterGrade("-") {
    if (student == nullptr)
        throw SystemException("Student cannot be null");
}

Student* Enrollment::getStudent() const { return student; }

void Enrollment::setScore(int index, double score) {
    if (index < 0 || index >= static_cast<int>(scores.size()))
        throw NotFoundException("Invalid assessment number");
    scores[index] = score;
}

void Enrollment::resizeScores(std::size_t count) { scores.resize(count, 0.0); }

double Enrollment::calculateAverage(const std::vector<Assessment*>& assessments) {
    double total = 0;
    for (std::size_t i = 0; i < assessments.size() && i < scores.size(); ++i)
        total += assessments[i]->contribution(scores[i]);
    // Bonus points cannot raise the average above 100.
    if (total > 100) total = 100;
    average = std::round(total * 100) / 100;
    return average;
}

bool Enrollment::passedAll(const std::vector<Assessment*>& assessments) const {
    for (std::size_t i = 0; i < assessments.size(); ++i) {
        double score = i < scores.size() ? scores[i] : 0;
        if (!assessments[i]->isPassing(score)) return false;
    }
    return true;
}

void Enrollment::setLetterGrade(const std::string& grade) { letterGrade = grade; }

double Enrollment::getAverage() const { return average; }

const std::string& Enrollment::getLetterGrade() const { return letterGrade; }

const std::vector<double>& Enrollment::getScores() const { return scores; }
