#ifndef ASSESSMENT_H
#define ASSESSMENT_H
#include <string>

class Assessment {
protected:
    std::string name;
    double weight;
    void checkRange(double score, double maxAllowed) const;
public:
    Assessment(const std::string& name, double weight);
    virtual ~Assessment();
    Assessment(const Assessment&) = delete;
    Assessment& operator=(const Assessment&) = delete;
    const std::string& getName() const;
    double getWeight() const;
    virtual void validateScore(double score) const = 0;
    // Converts the raw score to the 0-100 scale (a project may exceed 100 with bonus).
    virtual double toPercent(double score) const = 0;
    virtual bool isPassing(double score) const;
};

#endif
