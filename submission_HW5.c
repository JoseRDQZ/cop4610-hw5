/*
 * HOMEWORK-5: FCFS CPU Scheduler
 * Student Implementation Template
 *
 * INSTRUCTIONS:
 * Complete the implementation of the fcfs_scheduling() function below.
 * Follow the FCFS algorithm specifications exactly as provided.
 *
 * REQUIREMENTS:
 * - Implement First-Come, First-Served (FCFS) scheduling algorithm
 * - Sort processes by arrival time (use PID for tie-breaking)
 * - Calculate waiting time for each process
 * - Handle CPU idle time when no process is ready
 * - Do NOT modify the global ctx->processes[] array order
 * - Create a local copy for sorting if needed
 * - Update waiting times in the original global array
 *
 * 💡TIE-BREAKING RULE:
 * - Primary: Arrival Time (ascending - earlier arrivals first)
 * - Secondary: Process ID (ascending - lower PID first)
 * - Example: If P3 and P1 both arrive at time 0, schedule P1 first
 *
 * 👍FORMULAS (as per lecture slides):
 * - Turnaround Time (TAT) = Completion Time - Arrival Time
 * - Waiting Time (WT) = Turnaround Time - CPU Burst Time
 * - Average WT = Sum of all WT / Number of Processes
 * - Average TAT = Sum of all TAT / Number of Processes
 *
 * NOTE: You only need to calculate and store completion_time for each process.
 *       The framework will automatically calculate TAT and WT using the formulas above.
 *
 * ⚠️ GRADING CRITERIA:
 * - Correct FCFS implementation with proper tie-breaking
 * - Accurate completion time calculation for all processes
 * - Proper handling of CPU idle time
 * - Do not modify global process array order
 * - Exact output format matching expected results
 * - Code must compile without errors or warnings
 */

#include "fcfs_scheduler.h"

/**
 * ===============================================================================
 * FCFS Scheduling Algorithm Implementation
 * ===============================================================================
 *
 * @brief Implements the First-Come, First-Served scheduling algorithm
 *
 * @param ctx Pointer to SchedulerContext containing process information
 *
 * ALGORITHM STEPS:
 * 1. Reset all process states using reset_process_states(ctx)
 * 2. Create a local copy of processes for sorting
 * 3. Sort local copy by arrival time, then by PID (do NOT modify global array)
 * 4. Simulate FCFS scheduling *
 * 5. Call display_results(ctx, "FCFS") to output results
 *
 * IMPORTANT NOTES:
 * - Do NOT sort or modify the global ctx->processes[] array
 * - Only update the completion_time field in the global array
 * - Use a local copy for determining execution order
 * - The framework calculates TAT and WT from completion_time using:
 *   TAT = Completion Time - Arrival Time
 *   WT = TAT - Burst Time
 * - Ensure proper tie-breaking: Arrival Time → Process ID
 *
 * ===============================================================================
 */
void fcfs_scheduling(SchedulerContext *ctx)
{
    // Step1️⃣: Reset process states (clears previous scheduling data)
    reset_process_states(ctx);

    // Step2️⃣: Create a local copy of processes for sorting
    Process local_processes[MAX_PROCESSES];
    for (int i = 0; i < ctx->num_processes; i++) {
        local_processes[i] = ctx->processes[i];
    }

    // Step3️⃣: Sort the LOCAL copy by arrival time, then by PID
    for (int i = 0; i < ctx->num_processes - 1; i++) {
        for (int j = 0; j < ctx->num_processes - i - 1; j++) {
            if (local_processes[j].arrival_time > local_processes[j + 1].arrival_time ||
               (local_processes[j].arrival_time == local_processes[j + 1].arrival_time &&
                local_processes[j].pid > local_processes[j + 1].pid)) {
                Process temp = local_processes[j];
                local_processes[j] = local_processes[j + 1];
                local_processes[j + 1] = temp;
            }
        }
    }

    // Step4️⃣: Simulate FCFS scheduling and calculate completion times
    int current_time = 0;

    for (int k = 0; k < ctx->num_processes; k++) {
        // Step 4a: Handle CPU idle time
        if (current_time < local_processes[k].arrival_time) {
            current_time = local_processes[k].arrival_time;
        }

        // Step 4b: Calculate completion time for this process
        int completion_time = current_time + local_processes[k].burst_time;

        // Step 4c: Update completion_time in the GLOBAL array
        for (int gi = 0; gi < ctx->num_processes; gi++) {
            if (ctx->processes[gi].pid == local_processes[k].pid) {
                ctx->processes[gi].completion_time = completion_time;
                break;
            }
        }

        // Step 4d: Update current_time to the completion_time
        current_time = completion_time;
    }

    // Step5️⃣: Display results
    display_results(ctx, "FCFS");
}


/*
 *
 * Common Mistakes to Avoid:
 * -------------------------
 * ❌ Modifying the global array order (only update completion_time field!)
 * ❌ Forgetting to handle CPU idle time
 * ❌ Incorrect tie-breaking (should use PID as secondary key)
 * ❌ Updating wrong process in global array (match by PID, not index!)
 * ❌ Not resetting process states at the beginning
 * ❌ Forgetting to call display_results() at the end
 *
 */


