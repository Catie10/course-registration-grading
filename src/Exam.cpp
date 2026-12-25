// Author: Alpay Berberoglu
// Date: 24.12.2026

#include "Exam.h"
#include "Exceptions.h"

Exam::Exam(const std::string& name, double weight, double minScore)
    : Assessment(name, weight), minScore(minScore) {
    if (!(minScore >= 0 && minScore <= 100))
        throw InvalidScoreException("Minimum exam score must be between 0 and 100");
}

bool Exam::isPassing(double score) const { return score >= minScore; }

double Exam::getMaxScore() const { return 100; }

double Exam::contribution(double score) const { return getWeight() * score / 100; }
