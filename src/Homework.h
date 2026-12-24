#ifndef HOMEWORK_H
#define HOMEWORK_H
#include "Assessment.h"

class Homework : public Assessment {
private:
    double maxScore;
public:
    Homework(const std::string& name, double weight, double maxScore);
    void validateScore(double score) const override;
    double toPercent(double score) const override;
};

#endif
