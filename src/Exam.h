// Author: Alpay Berberoglu
// Date: 24.12.2026

#ifndef EXAM_H
#define EXAM_H
#include "Assessment.h"

// Exam graded out of 100; the student must reach minScore to pass the course.
class Exam : public Assessment {
private:
    double minScore;
public:
    Exam(const std::string& name, double weight, double minScore);
    double getMaxScore() const override;
    double contribution(double score) const override;
    bool isPassing(double score) const override;
};

#endif
