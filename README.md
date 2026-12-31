# Course Prerequisite Planner

A C++ command-line tool that answers two questions for students: **Which courses can I take next?** and **In what order can I complete the full course list?**

The planner checks prerequisites before ranking eligible courses by priority. It also uses topological sorting to produce a valid course order and detects cycles that make a complete ordering impossible.

[User guide](Final_Project/README.md) · [Tests and benchmarks](Final_Project/Testing.md) · [Screenshots](Final_Project/screenshots/)

## Try it

From the repository root, use a compiler that supports C++11 or later.

```bash
cd Final_Project
g++ -std=c++11 -Wall -Wextra main.cpp -o course_planner
./course_planner
```

### Example with the default courses

CS301 has the highest priority (10), but it requires both CS201 and MATH101. CS201 in turn requires CS101.

| Menu action | Expected result |
| --- | --- |
| Choose 6 to request a recommendation | MATH101 (5) outranks CS101 (1). |
| Choose 5 and set CS101 to 9, then choose 6 | CS101 becomes the top recommendation. |
| Choose 4 to mark CS101 complete, then choose 6 | CS201 (8) becomes eligible and outranks MATH101 (5). |

Choose 3 to see a valid order for all courses. Choose 0 to exit. Changes to priorities and completion status last only for the current session.

## Implementation

The project implements four data structures from scratch.

| Structure | Role |
| --- | --- |
| [Directed graph](Final_Project/Graph.h) | Stores prerequisite edges in an adjacency matrix. |
| [Hash table](Final_Project/HashTable.h) | Maps course codes to node indices using linear probing. |
| [Circular queue](Final_Project/Queue.h) | Holds courses ready for processing during topological sorting. |
| [Max-heap](Final_Project/MaxHeap.h) | Ranks eligible, unfinished courses by priority. The smaller node index wins ties. |

The planner supports up to 100 courses. For V courses and K eligible candidates, generating a course order takes O(V²) time. Recommending the next course takes O(V² + K log K) time, including prerequisite checks.

## Benchmark

From `Final_Project/`, compile the benchmark separately because it has its own `main()`.

```bash
g++ -std=c++11 -O2 -Wall -Wextra benchmark.cpp -o planner_benchmark
./planner_benchmark
```

The benchmark repeats course ordering 2,000 times for each chain of 10, 25, 50 and 100 courses. Timing includes output formatting but excludes graph construction and terminal rendering.

---

Siyuan Guo · CSC 300 Final Project · South Dakota State University
