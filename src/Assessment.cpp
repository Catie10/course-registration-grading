#include "Assessment.h"
#include "Exceptions.h"
#include <iomanip>
#include <sstream>

Assessment::Assessment(const std::string& name, double weight) : name(name), weight(weight) {
    if (name.empty())
        throw SystemException("Assessment name cannot be empty");
    if (!(weight > 0 && weight <= 100))
        throw WeightException("Weight must be greater than 0 and at most 100");
}

Assessment::~Assessment() {}

const std::string& Assessment::getName() const { return name; }

double Assessment::getWeight() const { return weight; }

bool Assessment::isPassing(double) const { return true; }

void Assessment::checkRange(double score, double maxAllowed) const {
    // Written as !(a && b) so that NaN is rejected too.
    if (!(score >= 0 && score <= maxAllowed)) {
        std::ostringstream msg;
        msg << std::fixed << std::setprecision(2)
            << "Score for " << name << " must be between 0 and " << maxAllowed;
        throw InvalidScoreException(msg.str());
    }
}
