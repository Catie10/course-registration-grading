// Author: Alpay Berberoglu
// Date: 24.12.2026

#include "Project.h"
#include "Exceptions.h"

Project::Project(const std::string& name, double weight, double bonusLimit)
    : Assessment(name, weight), bonusLimit(bonusLimit) {
    if (!(bonusLimit >= 0))
        throw InvalidScoreException("Bonus limit cannot be negative");
}

double Project::getMaxScore() const { return 100 + bonusLimit; }

double Project::contribution(double score) const { return getWeight() * score / 100; }
