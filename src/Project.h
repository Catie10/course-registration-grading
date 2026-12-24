// Author: Alpay Berberoglu
// Date: 24.12.2026

#ifndef PROJECT_H
#define PROJECT_H
#include "Assessment.h"

// Project graded out of 100, with up to bonusLimit extra points.
class Project : public Assessment {
private:
    double bonusLimit;
public:
    Project(const std::string& name, double weight, double bonusLimit);
    double getMaxScore() const override;
    double contribution(double score) const override;
};

#endif
