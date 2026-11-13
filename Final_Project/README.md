# Course Prerequisite Planner

CSC 300 Final Project  
Author: Siyuan Guo

## Overview

A C++ command-line application that helps users explore prerequisite
relationships, generate a valid course order, track completed courses,
and choose their next course based on user-assigned priorities.

## Features

- List courses, priorities, and completion states.
- Look up a course's direct prerequisites.
- Generate a valid course order using topological sorting.
- Detect circular prerequisite relationships.
- Mark courses completed after their prerequisites are satisfied.
- Set course priorities from 1 to 10.
- Recommend the highest-priority eligible unfinished course.
- Handle invalid menu choices, unknown courses, and invalid priorities.

## Data Structures

All four data structures are implemented manually.

| Structure | Implementation | Purpose |
|---|---|---|
| Directed graph | Adjacency matrix | Store courses and prerequisite relationships |
| Hash table | Fixed array with linear probing | Map course codes to graph node indices |
| Queue | Circular array | Process ready courses during topological sorting |
| Max-heap | Array-based binary heap | Rank eligible courses by priority |

When priorities are equal, the heap selects the smaller course node
index first.

## Requirements

- A C++ compiler supporting C++11 or later.
- A terminal.

The project was tested on macOS using Visual Studio Code and g++.

## Compile and Run

Open a terminal in the project folder.

Compile the application:

```bash
g++ -std=c++11 -Wall -Wextra main.cpp -o main
```

Run the application:

```bash
./main
```

Compile the performance benchmark separately:

```bash
g++ -std=c++11 -O2 -Wall -Wextra benchmark.cpp -o benchmark
```

Run the benchmark:

```bash
./benchmark
```

The application and benchmark each have their own main() function.
Compile each source file separately using the commands above.

## Menu

| Option | Action |
|---|---|
| 1 | List courses |
| 2 | View direct prerequisites |
| 3 | Generate course order |
| 4 | Mark a course as completed |
| 5 | Set course priority |
| 6 | Recommend next course |
| 0 | Exit |

Enter course codes exactly as displayed, including capitalization.

## Initial Course Data

| Code | Name | Priority | Completed |
|---|---|---|---|
| CS101 | Introduction to Programming | 1 | No |
| CS201 | Data Structures | 8 | No |
| MATH101 | Discrete Mathematics | 5 | No |
| CS301 | Algorithms | 10 | No |

Prerequisite relationships:

- CS101 -> CS201
- CS201 -> CS301
- MATH101 -> CS301

An edge points from a prerequisite to the course that requires it.

## Example Usage

1. Select option 2 and enter CS301.
   The program displays CS201 and MATH101.
2. Select option 5, enter CS101, and assign priority 9.
3. Select option 6.
   The program recommends CS101.
4. Select option 4 and enter CS101.
5. Select option 6 again.
   The program recommends CS201.

Course ordering includes all courses in the graph.
Recommendations exclude completed courses and require all direct
prerequisites to be completed.

## Important Operation Complexity

V is the number of courses, and K is the number of eligible courses.

| Operation | Time Complexity |
|---|---|
| Hash table lookup or insertion | Expected O(1) with a well-distributed hash and controlled load; worst-case O(V) as occupancy grows |
| Queue enqueue or dequeue | O(1) |
| Heap insertion or extraction | O(log K) |
| List courses | O(V) |
| Query direct prerequisites | O(V), including the prerequisite scan |
| Check and mark a course completed | O(V) |
| Generate course order | O(V²) |
| Recommend next course | O(V² + K log K) |

The graph's adjacency matrix uses O(V²) storage when capacity scales
with the number of courses. This implementation reserves a fixed
100-by-100 matrix.

## Testing

See Testing.md for data structure tests, integrated feature tests,
invalid input tests, and performance measurements.

The benchmark uses prerequisite chains with 10, 25, 50, and 100 courses.
Each measurement repeats course ordering 2,000 times. It excludes graph
construction and terminal rendering but includes output formatting.

## Project Files

| File | Purpose |
|---|---|
| main.cpp | Interactive application |
| Course.h | Course record definition |
| HashTable.h | Course code lookup |
| Graph.h | Prerequisite graph and planner operations |
| Queue.h | Queue used for topological sorting |
| MaxHeap.h | Priority-based course selection |
| benchmark.cpp | Performance benchmark |
| Testing.md | Test records and performance results |
| README.md | Project overview and running instructions |
| screenshots/ | Application and benchmark screenshots |

## Limitations

- The graph, queue, and heap support up to 100 courses or elements.
- The hash table has 101 slots and does not resize.
- Course codes are case-sensitive.
- The menu uses predefined courses and prerequisite relationships.
- Completion states and priority changes reset when the application exits.
- The current menu cannot add prerequisite relationships. Cycle detection
  was tested using a temporary test program.