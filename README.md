Name: Jose Rodriguez
PID: 6492614
Section: COP 4610 U02
FIU Email: jrodr1621@fiu.edu

Homework: FCFS CPU Scheduling (HW5)

Implementation Description:
I implemented the required function in submission_HW5.c:

- fcfs_scheduling(SchedulerContext *ctx):
  Implements the First-Come, First-Served (FCFS) CPU scheduling algorithm.
  It resets all process states, creates a local copy of the processes for sorting,
  sorts them by arrival time (and by PID in case of ties), and simulates CPU execution.
  For each process, it calculates its completion time while properly handling CPU idle
  time when no process is ready. The completion_time values are updated in the global
  process array, which the framework then uses to compute turnaround time (TAT) and
  waiting time (WT). Finally, it calls display_results(ctx, "FCFS") to print the results.

Error Handling:
- Handles CPU idle time correctly by updating current_time to the next arrival time
  if no process is ready.
- Ensures that the global process array (ctx->processes) is not modified except for
  completion_time updates.
- Properly applies the tie-breaking rule using process ID when multiple processes
  have the same arrival time.
- Compiles without warnings or errors using gcc -std=c17 -Wall -Wextra -Werror.

Testing:
- Tested using all four provided input test files (input1.txt through input4.txt).
- Each output (student_output#.txt) was compared to the corresponding expected output
  using diff -u.
- All test cases matched exactly with the expected outputs.
- Minor newline formatting differences (e.g., “No newline at end of file”) were observed
  but do not affect grading.
- The program compiles and runs correctly using the provided Makefile.

Lecture Examples Adapted:
This implementation adapts concepts from Module 2 CPU Scheduling lecture slides:
- FCFS Scheduling: Turnaround and Waiting Time calculations follow formulas from lecture.
- Sorting: Implemented tie-breaking by PID as discussed in class examples.
- Idle CPU Handling: Incorporated the “CPU waits until next arrival” logic shown in examples.

Note:
-A Makefile is included for manual compilation convenience.
-The autograder may use the framework-provided Makefile during evaluation.

End of README
