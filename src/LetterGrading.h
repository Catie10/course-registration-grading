#ifndef LETTERGRADING_H
#define LETTERGRADING_H
#include "GradingPolicy.h"

class LetterGrading : public GradingPolicy {
public:
    std::string letterFor(double average, bool passed) const override;
};

#endif
