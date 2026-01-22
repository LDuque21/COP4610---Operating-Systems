/*
 * ===============================================================================
 * SHORTEST JOB FIRST (SJF) - NON-PREEMPTIVE SCHEDULING ALGORITHM - STUDENT IMPLEMENTATION
 * ===============================================================================
 * 
 * 📁 IMPORTANT: Rename this file to "sjf.c" for testing and submission
 * 
 * ALGORITHM OVERVIEW:
 * SJF is a non-preemptive scheduling algorithm that selects the process with
 * the shortest execution time from among all ready processes.
 * 
 * KEY CONCEPTS:
 * - Non-preemptive: Once selected, process runs to completion
 * - Selection Criteria: Shortest burst time among ready processes
 * - Dynamic: Cannot pre-sort; must choose best process at each decision point
 * - Optimal: Minimizes average waiting time for given process set
 * 
 * ALGORITHM BEHAVIOR:
 * - At each decision point, examine all processes that have arrived
 * - Select the one with shortest burst time (handle ties appropriately)
 * - Execute selected process completely before making next choice
 * - Continue until all processes complete
 * 
 * TIE-BREAKING RULE: Burst time → Arrival time → Process ID
 * 
 * IMPORTANT FRAMEWORK DETAILS:
 * - Use reset_process_states(ctx) to initialize process states
 * - Use display_results(ctx, "SJF") to show final results
 * - Track which processes have completed to avoid re-selection
 * - Calculate waiting time when each process starts execution
 * ===============================================================================
 */

#include "scheduler.h"

/**
 * SJF Non-Preemptive Scheduling Implementation
 * 
 * @param ctx - Scheduler context containing process information
 * 
 * ALGORITHM REQUIREMENTS:
 * 1. Reset all process states to initial values
 * 2. Repeatedly select shortest job among ready processes
 * 3. Execute selected process to completion (non-preemptive)
 * 4. Calculate waiting time when process starts
 * 5. Continue until all processes finish
 * 6. Display results using framework function
 * 
 * SIMULATION APPROACH:
 * - Make scheduling decisions dynamically as time progresses
 * - Consider only processes that have arrived and not yet completed
 * - Apply tie-breaking rules when multiple processes have same burst time
 * - Handle CPU idle periods when no process is ready
 */
void sjf_non_preemptive_scheduling(SchedulerContext *ctx)
{
    // Reset all processes to initial state
    reset_process_states(ctx);

    /* ================================================================
     * YOUR IMPLEMENTATION HERE
     * 
     * DESIGN CONSIDERATIONS:
     * 
     * 1. Process Selection:
     *    - How do you find the shortest job among ready processes?
     *    - What makes a process "ready" for execution?
     *    - How do you handle ties in burst time?
     *    - What if no process is currently ready?
     * 
     * 2. State Tracking:
     *    - How do you track which processes have completed?
     *    - How do you know when all processes are finished?
     *    - How do you track total elapsed time in the simulation?
     * 
     * 3. Execution Logic:
     *    - When does the selected process start and finish?
     *    - How do you prevent completed processes from being selected again?
     *    - What happens during CPU idle time?
     * 
     * 4. Decision Points:
     *    - When do you need to make a new scheduling decision?
     *    - How do you advance time when no process is ready?
     *    - How do you ensure all processes eventually get selected?
     * 
     * FRAMEWORK HINTS:
     * - Track completion status to avoid re-selecting finished processes
     * - Consider all three tie-breaking criteria in order
     * - Update waiting_time field when process begins execution
     * - Use INT_MAX for comparisons when finding minimum values
     * 
     * DEBUGGING TIPS:
     * - Test with processes having different burst times
     * - Verify tie-breaking works with identical burst times
     * - Check handling of processes arriving at different times
     * ================================================================ */
    

    // For SJF, check burst, then arrival, then pid for Tie-Breaker
    // Make sure that the process can actually be run based on the arrival and current time

    reset_process_states(ctx);

    int current_time = 0;
    int completed = 0; // Tracks number of completed processes

    while (completed < ctx->num_processes)
    {
        int order_idx = -1; // This needs to be reset every time a process completes
        // Also makes sure if a process completes and no other processes have arrived, they do not run

        for (int i = 0; i < ctx->num_processes; i++)
        {
            if (!ctx->processes[i].is_completed &&
                ctx->processes[i].arrival_time <= current_time)
            {
                if (order_idx == -1 || // This is set in place so that order_idx takes in the first valid process
                    // Tie breaking logic
                    (ctx->processes[i].burst_time < ctx->processes[order_idx].burst_time) ||

                    (ctx->processes[i].burst_time == ctx->processes[order_idx].burst_time &&
                        ctx->processes[i].arrival_time < ctx->processes[order_idx].arrival_time) ||

                    (ctx->processes[i].burst_time == ctx->processes[order_idx].burst_time &&
                        ctx->processes[i].arrival_time == ctx->processes[order_idx].arrival_time &&
                        ctx->processes[i].pid < ctx->processes[order_idx].pid))
                {
                    order_idx = i;
                }
            }
        }

        if (order_idx == -1) { // Looks odd, but it makes sure a current_time matches arrival if not 0
            current_time++;
            continue; // Skips the rest of the loop if 
        }

        Process *pp = &ctx->processes[order_idx];

        // Time calculations
        pp->completion_time = current_time + pp->burst_time;
        pp->turnaround_time = pp->completion_time - pp->arrival_time;
        pp->waiting_time = pp->turnaround_time - pp->burst_time;
        pp->is_completed = true;

        current_time += pp->burst_time; // Keeps tracking current_time
        completed++; // Adds to the completed counter
    }
    
    // Display final results
    display_results(ctx, "SJF");
}