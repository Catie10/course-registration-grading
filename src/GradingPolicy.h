// Author: Alpay Berberoglu
// Date: 24.12.2026

#ifndef GRADINGPOLICY_H
#define GRADINGPOLICY_H
#include <string>

// Strategy pattern: each course holds a policy that can be replaced while it is Open.
class GradingPolicy {
public:
    virtual ~GradingPolicy();
    virtual std::string letterFor(double average, bool passed) const = 0;
};

#endif
