#include "Exam.h"
#include "Exceptions.h"

Exam::Exam(const std::string& name, double weight, double minScore)
    : Assessment(name, weight), minScore(minScore) {
    if (!(minScore >= 0 && minScore <= 100))
        throw InvalidScoreException("Minimum exam score must be between 0 and 100");
}

void Exam::validateScore(double score) const { checkRange(score, 100); }

double Exam::toPercent(double score) const { return score; }

bool Exam::isPassing(double score) const { return score >= minScore; }
