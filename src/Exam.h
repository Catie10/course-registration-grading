#ifndef EXAM_H
#define EXAM_H
#include "Assessment.h"

class Exam : public Assessment {
private:
    double minScore;
public:
    Exam(const std::string& name, double weight, double minScore);
    void validateScore(double score) const override;
    double toPercent(double score) const override;
    bool isPassing(double score) const override;
};

#endif
