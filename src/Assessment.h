// Author: Alpay Berberoglu
// Date: 24.12.2026

#ifndef ASSESSMENT_H
#define ASSESSMENT_H
#include <string>

// Abstract graded component of a course (exam, homework or project).
class Assessment {
private:
    std::string name;
    double weight;
public:
    Assessment(const std::string& name, double weight);
    virtual ~Assessment();
    Assessment(const Assessment&) = delete;
    Assessment& operator=(const Assessment&) = delete;
    const std::string& getName() const;
    double getWeight() const;
    virtual double getMaxScore() const = 0;
    // Throws InvalidScoreException if the score is not between 0 and getMaxScore().
    void validateScore(double score) const;
    // Returns the points that the score adds to the course average.
    virtual double contribution(double score) const = 0;
    // True by default; only exams have a minimum requirement.
    virtual bool isPassing(double score) const;
};

#endif
