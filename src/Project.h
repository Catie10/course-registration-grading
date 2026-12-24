#ifndef PROJECT_H
#define PROJECT_H
#include "Assessment.h"

class Project : public Assessment {
private:
    double bonusLimit;
public:
    Project(const std::string& name, double weight, double bonusLimit);
    void validateScore(double score) const override;
    double toPercent(double score) const override;
};

#endif
