#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include "Course.h"
#include "HashTable.h"
#include "Queue.h"
#include "MaxHeap.h"

class Graph {
private:
    static const int MAX_COURSES = 100;

    Course courses[MAX_COURSES];
    bool edges[MAX_COURSES][MAX_COURSES] = {};
    HashTable courseIndex;
    int courseCount = 0;

public:
    bool addCourse(const Course& course) {
        if (courseCount >= MAX_COURSES
            || courseIndex.find(course.code) != -1) {
            return false;
        }

        if (!courseIndex.insert(course.code, courseCount)) {
            return false;
        }

        courses[courseCount] = course;
        ++courseCount;
        return true;
    }

    bool addPrerequisite(const std::string& prerequisiteCode,
                         const std::string& courseCode) {
        int prerequisite = courseIndex.find(prerequisiteCode);
        int course = courseIndex.find(courseCode);

        if (prerequisite == -1 || course == -1
            || prerequisite == course || edges[prerequisite][course]) {
            return false;
        }

        edges[prerequisite][course] = true;
        return true;
    }

    void printPrerequisites(const std::string& courseCode) const {
        int course = courseIndex.find(courseCode);

        if (course == -1) {
            std::cout << "Course not found: " << courseCode << '\n';
            return;
        }

        std::cout << "Prerequisites for " << courseCode << ":\n";
        bool found = false;

        for (int prerequisite = 0;
             prerequisite < courseCount;
             ++prerequisite) {
            if (edges[prerequisite][course]) {
                std::cout << "- " << courses[prerequisite].code << '\n';
                found = true;
            }
        }

        if (!found) {
            std::cout << "None\n";
        }
    }

        bool printCourseOrder() const {
        int remainingPrerequisites[MAX_COURSES] = {};
        int order[MAX_COURSES] = {};
        int processedCount = 0;
        Queue ready;

        // Count incoming edges for each course.
        for (int prerequisite = 0;
             prerequisite < courseCount;
             ++prerequisite) {
            for (int course = 0; course < courseCount; ++course) {
                if (edges[prerequisite][course]) {
                    ++remainingPrerequisites[course];
                }
            }
        }

        // Start with courses that have no prerequisites.
        for (int course = 0; course < courseCount; ++course) {
            if (remainingPrerequisites[course] == 0) {
                ready.enqueue(course);
            }
        }

        int current = -1;

        while (ready.dequeue(current)) {
            order[processedCount] = current;
            ++processedCount;

            for (int course = 0; course < courseCount; ++course) {
                if (edges[current][course]) {
                    --remainingPrerequisites[course];

                    if (remainingPrerequisites[course] == 0) {
                        ready.enqueue(course);
                    }
                }
            }
        }

        if (processedCount != courseCount) {
            std::cout << "Circular prerequisites detected.\n";
            std::cout << "Cannot generate a complete course order.\n";
            return false;
        }

        std::cout << "Valid course order:\n";

        if (courseCount == 0) {
            std::cout << "No courses available.\n";
            return true;
        }

        for (int index = 0; index < processedCount; ++index) {
            if (index > 0) {
                std::cout << " -> ";
            }

            std::cout << courses[order[index]].code;
        }

        std::cout << '\n';
        return true;
    }
        bool markCompleted(const std::string& courseCode) {
        int course = courseIndex.find(courseCode);

        if (course == -1) {
            return false;
        }

        // Require all direct prerequisites to be completed first.
        for (int prerequisite = 0;
             prerequisite < courseCount;
             ++prerequisite) {
            if (edges[prerequisite][course]
                && !courses[prerequisite].completed) {
                return false;
            }
        }

        courses[course].completed = true;
        return true;
    }

    void recommendNextCourse() const {
        MaxHeap eligibleCourses;

        for (int course = 0; course < courseCount; ++course) {
            if (courses[course].completed) {
                continue;
            }

            bool eligible = true;

            for (int prerequisite = 0;
                 prerequisite < courseCount;
                 ++prerequisite) {
                if (edges[prerequisite][course]
                    && !courses[prerequisite].completed) {
                    eligible = false;
                    break;
                }
            }

            if (eligible) {
                eligibleCourses.insert(course, courses[course].priority);
            }
        }

        MaxHeap::Item recommendation = {-1, 0};

        if (!eligibleCourses.extractMax(recommendation)) {
            std::cout << "No eligible unfinished courses available.\n";
            return;
        }

        const Course& course = courses[recommendation.courseIndex];

        std::cout << "Recommended course: " << course.code
                  << " - " << course.name << '\n';
        std::cout << "Priority: " << course.priority << '\n';
    }

        void printCourses() const {
        for (int index = 0; index < courseCount; ++index) {
            const Course& course = courses[index];

            std::cout << course.code << " - " << course.name
                      << " | Priority: " << course.priority
                      << " | Completed: "
                      << (course.completed ? "Yes" : "No") << '\n';
        }
    }

    bool setPriority(const std::string& courseCode, int priority) {
        int course = courseIndex.find(courseCode);

        if (course == -1 || priority < 1 || priority > 10) {
            return false;
        }

        courses[course].priority = priority;
        return true;
    }
};

#endif