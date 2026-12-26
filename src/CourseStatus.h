// Author: Hatice Tugba Bayraktar
// Date: 25.12.2026
#ifndef COURSESTATUS_H
#define COURSESTATUS_H
#include <string>

enum class CourseStatus { Open, Grading, Finalized };

std::string toString(CourseStatus s);

#endif
