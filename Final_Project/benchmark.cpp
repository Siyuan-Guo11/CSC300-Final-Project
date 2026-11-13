#include <chrono>
#include <iomanip>
#include <iostream>
#include <streambuf>
#include <string>
#include "Graph.h"

// Discard output so terminal rendering does not affect the measurement.
class NullBuffer : public std::streambuf {
protected:
    int_type overflow(int_type character) override {
        return traits_type::not_eof(character);
    }
};

int main() {
    const int sizes[] = {10, 25, 50, 100};
    const int repetitions = 2000;

    NullBuffer nullBuffer;
    std::ostream discardedOutput(&nullBuffer);

    std::cout << "Courses,Edges,Repetitions,Average_us\n";

    for (int size : sizes) {
        Graph planner;

        for (int index = 0; index < size; ++index) {
            std::string code = "C" + std::to_string(index);

            if (!planner.addCourse({code, "Test Course", 1, false})) {
                std::cerr << "Failed to add a course.\n";
                return 1;
            }
        }

        // Build a chain: C0 -> C1 -> C2 -> ...
        for (int index = 1; index < size; ++index) {
            std::string previous = "C" + std::to_string(index - 1);
            std::string current = "C" + std::to_string(index);

            if (!planner.addPrerequisite(previous, current)) {
                std::cerr << "Failed to add a prerequisite.\n";
                return 1;
            }
        }

        std::streambuf* originalBuffer =
            std::cout.rdbuf(discardedOutput.rdbuf());

        // Check the graph and warm up before timing.
        bool valid = planner.printCourseOrder();

        if (!valid) {
            std::cout.rdbuf(originalBuffer);
            std::cerr << "The test graph contains a cycle.\n";
            return 1;
        }

        auto start = std::chrono::steady_clock::now();

        for (int run = 0; run < repetitions; ++run) {
            planner.printCourseOrder();
        }

        auto finish = std::chrono::steady_clock::now();

        std::cout.rdbuf(originalBuffer);

        double totalMicroseconds =
            std::chrono::duration<double, std::micro>(
                finish - start
            ).count();

        double averageMicroseconds = totalMicroseconds / repetitions;

        std::cout << size << ','
                  << size - 1 << ','
                  << repetitions << ','
                  << std::fixed << std::setprecision(3)
                  << averageMicroseconds << '\n';
    }

    return 0;
}