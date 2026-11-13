#include <iostream>
#include <sstream>
#include <string>
#include "Graph.h"

int main() {
    Graph planner;

    bool coursesAdded =
        planner.addCourse({"CS101", "Introduction to Programming", 1, false})
        && planner.addCourse({"CS201", "Data Structures", 8, false})
        && planner.addCourse({"MATH101", "Discrete Mathematics", 5, false})
        && planner.addCourse({"CS301", "Algorithms", 10, false});

    bool prerequisitesAdded =
        planner.addPrerequisite("CS101", "CS201")
        && planner.addPrerequisite("CS201", "CS301")
        && planner.addPrerequisite("MATH101", "CS301");

    if (!coursesAdded || !prerequisitesAdded) {
        std::cerr << "Failed to set up course data.\n";
        return 1;
    }

    std::string choice;
    std::string courseCode;

    while (true) {
        std::cout << "\nCourse Prerequisite Planner\n"
                  << "1. List courses\n"
                  << "2. View direct prerequisites\n"
                  << "3. Generate course order\n"
                  << "4. Mark a course as completed\n"
                  << "5. Set course priority\n"
                  << "6. Recommend next course\n"
                  << "0. Exit\n"
                  << "Choose an option: ";

        if (!std::getline(std::cin, choice)) {
            break;
        }

        if (choice == "0") {
            break;
        }

        if (choice == "1") {
            planner.printCourses();
        } else if (choice == "2") {
            std::cout << "Enter course code (example CS301): ";

            if (!std::getline(std::cin, courseCode)) {
                break;
            }

            planner.printPrerequisites(courseCode);
        } else if (choice == "3") {
            planner.printCourseOrder();
        } else if (choice == "4") {
            std::cout << "Enter course code: ";

            if (!std::getline(std::cin, courseCode)) {
                break;
            }

            if (planner.markCompleted(courseCode)) {
                std::cout << "Course marked as completed.\n";
            } else {
                std::cout << "Unable to complete course. Check the code "
                          << "and complete its prerequisites first.\n";
            }
        } else if (choice == "5") {
            std::cout << "Enter course code: ";

            if (!std::getline(std::cin, courseCode)) {
                break;
            }

            std::cout << "Enter priority (1-10): ";
            std::string priorityInput;

            if (!std::getline(std::cin, priorityInput)) {
                break;
            }

            std::istringstream input(priorityInput);
            int priority = 0;
            char extra;

            if (!(input >> priority) || (input >> extra)) {
                std::cout << "Please enter a whole number from 1 to 10.\n";
            } else if (planner.setPriority(courseCode, priority)) {
                std::cout << "Priority updated.\n";
            } else {
                std::cout << "Unknown course or priority outside 1-10.\n";
            }
        } else if (choice == "6") {
            planner.recommendNextCourse();
        } else {
            std::cout << "Invalid option. Please try again.\n";
        }
    }

    std::cout << "Goodbye!\n";
    return 0;
}