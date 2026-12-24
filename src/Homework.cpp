// Author: Alpay Berberoglu
// Date: 24.12.2026

#include "Homework.h"
#include "Exceptions.h"

Homework::Homework(const std::string& name, double weight, double maxScore)
    : Assessment(name, weight), maxScore(maxScore) {
    if (!(maxScore > 0))
        throw InvalidScoreException("Maximum homework score must be positive");
}

double Homework::getMaxScore() const { return maxScore; }

double Homework::contribution(double score) const { return getWeight() * score / maxScore; }
