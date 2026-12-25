// Author: Alpay Berberoglu
// Date: 24.12.2026

#ifndef HOMEWORK_H
#define HOMEWORK_H
#include "Assessment.h"

// Homework graded out of maxScore.
class Homework : public Assessment {
private:
    double maxScore;
public:
    Homework(const std::string& name, double weight, double maxScore);
    double getMaxScore() const override;
    double contribution(double score) const override;
};

#endif
