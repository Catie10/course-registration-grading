#include "Project.h"
#include "Exceptions.h"

Project::Project(const std::string& name, double weight, double bonusLimit)
    : Assessment(name, weight), bonusLimit(bonusLimit) {
    if (!(bonusLimit >= 0))
        throw InvalidScoreException("Bonus limit cannot be negative");
}

void Project::validateScore(double score) const { checkRange(score, 100 + bonusLimit); }

double Project::toPercent(double score) const { return score; }
