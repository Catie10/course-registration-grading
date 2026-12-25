// Author: Hatice Tugba Bayraktar
// Date: 25.12.2026
#include "CourseStatus.h"

std::string toString(CourseStatus s) {
    switch (s) {
        case CourseStatus::Open: return "Open";
        case CourseStatus::Grading: return "Grading";
        case CourseStatus::Finalized: return "Finalized";
    }
    return "Unknown";
}
