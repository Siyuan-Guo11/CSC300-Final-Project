# Course Prerequisite Planner — Testing

## Test Environment

- Language: C++
- Editor: Visual Studio Code
- Operating system: macOS
- Compile command: `g++ -std=c++11 -Wall -Wextra main.cpp -o main`
- Run command: `./main`

## Data Structure Tests

These tests were performed using temporary test versions of main.cpp
before the interactive menu was added.

| ID | Test | Expected Result | Status |
|---|---|---|---|
| DS01 | Find CS101 in the hash table | Return index 0 | Pass |
| DS02 | Find unknown course CS999 | Return -1 | Pass |
| DS03 | Update the index associated with CS301 | Return the updated index 4 | Pass |
| DS04 | Enqueue 10, 20, 30 and dequeue all elements | Return 10, 20, 30 in order | Pass |
| DS05 | Dequeue from an empty queue | Return false | Pass |
| DS06 | Reuse the queue after emptying it | Insert and remove 40 successfully | Pass |
| DS07 | Extract heap items with priorities 3, 8, 5, 8 | Return priorities 8, 8, 5, 3 | Pass |
| DS08 | Extract heap items with equal priorities | Return the smaller course index first | Pass |
| DS09 | Extract from an empty heap | Return false | Pass |
| DS10 | Reuse the heap after emptying it | Insert and extract course index 4 with priority 10 | Pass |

## Integrated Feature Tests

| ID | Test | Expected Result | Status |
|---|---|---|---|
| F01 | Query direct prerequisites of CS301 | Display CS201 and MATH101 | Pass |
| F02 | Query direct prerequisites of CS101 | Display None | Pass |
| F03 | Query unknown course CS999 | Display Course not found | Pass |
| F04 | Generate a course order | Display CS101 -> MATH101 -> CS201 -> CS301 | Pass |
| F05 | Generate the course order again | Produce the same valid order | Pass |
| F06 | Add CS301 -> CS101 to create a cycle | Detect circular prerequisites | Pass |
| F07 | Generate an order for an empty graph | Display No courses available | Pass |
| F08 | Recommend a course with none completed | Recommend MATH101 with priority 5 | Pass |
| F09 | Mark CS301 completed before its prerequisites | Reject the operation | Pass |
| F10 | Complete CS101 and request a recommendation | Recommend CS201 with priority 8 | Pass |
| F11 | Complete CS201 and request a recommendation | Recommend MATH101 with priority 5 | Pass |
| F12 | Complete MATH101 and request a recommendation | Recommend CS301 with priority 10 | Pass |
| F13 | Complete all courses and request a recommendation | Display No eligible unfinished courses available | Pass |
| F14 | Mark unknown course CS999 completed | Reject the operation | Pass |

The cycle test used a temporary graph containing the additional edge
CS301 -> CS101. This edge is absent from the interactive application's
initial data.

## Interactive Menu and Invalid Input Tests

Start a fresh program session before running this sequence.

| ID | Action | Expected Result | Actual Result | Status |
|---|---|---|---|---|
| M01 | Select option 1 | Display all four courses | To be recorded | Pending |
| M02 | Enter menu option 9 | Display Invalid option and show the menu again | To be recorded | Pending |
| M03 | Select option 2 and enter CS999 | Display Course not found | To be recorded | Pending |
| M04 | Select option 4 and enter CS301 | Reject completion because prerequisites are unfinished | To be recorded | Pending |
| M05 | Select option 5, enter CS101, then abc | Reject the nonnumeric priority | To be recorded | Pending |
| M06 | Select option 5, enter CS101, then 11 | Reject the out-of-range priority | To be recorded | Pending |
| M07 | Select option 1 after the rejected changes | CS101 still has priority 1 and Completed: No | To be recorded | Pending |
| M08 | Select option 6 | Recommend MATH101 with priority 5 | To be recorded | Pending |
| M09 | Set CS101 priority to 9 | Display Priority updated | To be recorded | Pending |
| M10 | Select option 6 | Recommend CS101 with priority 9 | To be recorded | Pending |
| M11 | Mark CS101 completed, then select option 6 | Recommend CS201 with priority 8 | To be recorded | Pending |
| M12 | Select option 0 | Display Goodbye and exit | To be recorded | Pending |

## Performance Testing

### Method

The benchmark measured printCourseOrder() using graphs containing
10, 25, 50, and 100 courses.

Each graph formed a prerequisite chain:
C0 -> C1 -> C2 -> ... -> C(n-1).

Each measurement repeated the operation 2,000 times after one warm-up
call. Timing used std::chrono::steady_clock. Graph construction was
excluded from the measurement.

Output was redirected to a discard buffer to exclude terminal rendering.
The measurement still included result formatting and stream operations.

Compile command:
`g++ -std=c++11 -O2 -Wall -Wextra benchmark.cpp -o benchmark`

Run command:
`./benchmark`

### Results

| Courses | Edges | Repetitions | Average Time per Operation |
|---|---|---|---|
| 10 | 9 | 2,000 | 1.148 microseconds |
| 25 | 24 | 2,000 | 1.634 microseconds |
| 50 | 49 | 2,000 | 4.661 microseconds |
| 100 | 99 | 2,000 | 15.813 microseconds |

### Observation

Average execution time increased as the number of courses increased.
Increasing the input from 10 to 100 courses increased the measured
time by approximately 13.8 times.

The implementation uses an adjacency matrix. Counting prerequisites
and processing outgoing edges require scanning the matrix, giving
the sorting algorithm O(V²) time complexity, where V is the number
of courses.

The measured ratios do not exactly follow a quadratic curve.
These small-input measurements also include fixed overhead and output
formatting, and are affected by compiler optimization and system activity.
The complexity analysis follows from the implementation's loops.

### Limitations

These results cover chain-shaped graphs with up to 100 courses.
They represent one benchmark run on the test computer.
Other graph shapes and larger inputs were not measured.

## Screenshots

Save screenshots in a screenshots folder inside the project.

- normal_operation.png — A successful prerequisite query or recommendation.
- invalid_input.png — An invalid input message followed by continued operation.

## Current Limitations

- The graph supports up to 100 courses.
- The queue and heap each support up to 100 elements.
- The hash table has 101 slots and does not resize.
- Course codes are case-sensitive.
- Completion states and changed priorities reset when the program restarts.