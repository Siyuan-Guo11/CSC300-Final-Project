#ifndef COURSE_H
#define COURSE_H

#include <string>

struct Course {
    std::string code;
    std::string name;
    int priority;
    bool completed;
};

#endif