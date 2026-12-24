// Author: Alpay Berberoglu
// Date: 24.12.2026

#include "PassFailGrading.h"

namespace {
    const double PASS_LIMIT = 60;
}

std::string PassFailGrading::letterFor(double average, bool passed) const {
    return (passed && average >= PASS_LIMIT) ? "YT" : "YZ";
}
