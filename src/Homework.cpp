#include "Homework.h"
#include "Exceptions.h"

Homework::Homework(const std::string& name, double weight, double maxScore)
    : Assessment(name, weight), maxScore(maxScore) {
    if (!(maxScore > 0))
        throw InvalidScoreException("Maximum homework score must be positive");
}

void Homework::validateScore(double score) const { checkRange(score, maxScore); }

double Homework::toPercent(double score) const { return score / maxScore * 100; }
