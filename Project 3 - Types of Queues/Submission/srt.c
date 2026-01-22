/*
 * ===============================================================================
 * SHORTEST REMAINING TIME (SRT) - PREEMPTIVE SCHEDULING ALGORITHM - STUDENT IMPLEMENTATION
 * ===============================================================================
 * 
 * 📁 IMPORTANT: Rename this file to "srt.c" for testing and submission
 * 
 * ALGORITHM OVERVIEW:
 * SRT is the preemptive version of SJF that can interrupt a running process
 * when a new process arrives with shorter remaining execution time.
 * 
 * KEY CONCEPTS:
 * - Preemptive: Can interrupt currently running process
 * - Selection Criteria: Shortest remaining time among ready processes
 * - Dynamic: Re-evaluate best choice every time unit
 * - Optimal: Minimizes average waiting time (preemptive version)
 * 
 * ALGORITHM BEHAVIOR:
 * - Execute processes one time unit at a time
 * - After each time unit, re-evaluate which process should run next
 * - Select process with shortest remaining time among ready processes
 * - Handle process completion and calculate final times
 * 
 * TIE-BREAKING RULE: Remaining time → Arrival time → Process ID
 * 
 * IMPORTANT FRAMEWORK DETAILS:
 * - Use reset_process_states(ctx) to initialize (sets remaining_time = burst_time)
 * - Use display_results(ctx, "SRT") to show final results
 * - Track remaining_time field for each process as it decreases
 * - Calculate turnaround_time and waiting_time when process completes
 * ===============================================================================
 */

#include "scheduler.h"
#include <complex.h>

/**
 * SRT Preemptive Scheduling Implementation
 * 
 * @param ctx - Scheduler context containing process information
 * 
 * ALGORITHM REQUIREMENTS:
 * 1. Reset all process states (initializes remaining_time = burst_time)
 * 2. Execute one time unit at a time to allow preemption
 * 3. Re-select best process after each time unit
 * 4. Handle process completion and calculate final times
 * 5. Continue until all processes finish
 * 6. Display results using framework function
 * 
 * SIMULATION APPROACH:
 * - Advance time in single unit increments
 * - Make scheduling decision at each time step
 * - Select process with shortest remaining time among ready processes
 * - Detect completion and calculate times when remaining_time reaches zero
 */
void srt_preemptive_scheduling(SchedulerContext *ctx)
{
    // Reset all processes to initial state
    reset_process_states(ctx);

    /* ================================================================
     * YOUR IMPLEMENTATION HERE
     * 
     * DESIGN CONSIDERATIONS:
     * 
     * 1. Time Management:
     *    - How do you execute processes in single time unit increments?
     *    - When do you make scheduling decisions?
     *    - How do you track total elapsed time?
     *    - When do you know all processes are complete?
     * 
     * 2. Process Selection:
     *    - How do you find the process with shortest remaining time?
     *    - What makes a process eligible for selection?
     *    - How do you handle ties in remaining time?
     *    - What if no process is ready at current time?
     * 
     * 3. Execution Logic:
     *    - How do you execute a process for exactly one time unit?
     *    - How do you update the remaining execution time?
     *    - When does preemption occur?
     * 
     * 4. Completion Handling:
     *    - How do you detect when a process finishes?
     *    - What times need to be calculated upon completion?
     *    - How do you prevent completed processes from being selected?
     * 
     * FRAMEWORK HINTS:
     * - Use remaining_time field to track execution progress
     * - Calculate turnaround_time = completion_time - arrival_time
     * - Calculate waiting_time = turnaround_time - burst_time
     * - Consider all tie-breaking criteria in order
     * 
     * DEBUGGING TIPS:
     * - Test with processes arriving at different times
     * - Verify preemption occurs when shorter job arrives
     * - Check that remaining times decrease correctly
     * - Ensure completion detection works properly
     * ================================================================ */
    
    int current_time = 0;
    int completed = 0;
    int order_idx = -1; // Establishes the index of the order of execution

    while (completed < ctx->num_processes)
    {
        order_idx = -1; // Needs to reset with every completed proces
        
        for(int i = 0; i < ctx->num_processes; i++)
        {
            Process *pp = &ctx->processes[i];

            if (!pp->is_completed && pp->arrival_time <= current_time) 
            {
                if (order_idx == -1 || // This is set in place so that order_idx takes in the first valid process

                // Tie-breaking logic
                (ctx->processes[i].remaining_time < ctx->processes[order_idx].remaining_time) ||

                (ctx->processes[i].remaining_time == ctx->processes[order_idx].remaining_time &&
                    ctx->processes[i].arrival_time < ctx->processes[order_idx].arrival_time) ||

                (ctx->processes[i].remaining_time == ctx->processes[order_idx].remaining_time &&
                    ctx->processes[i].arrival_time == ctx->processes[order_idx].arrival_time &&
                    ctx->processes[i].pid < ctx->processes[order_idx].pid))
                {
                order_idx = i;
                }
            }
        }
        if (order_idx == -1)
        {
            current_time++; // Only increases current if no process is ready
            continue; // Skips rest of loop since it cannot make calculations
        }

        Process *pp = &ctx->processes[order_idx]; // Pointer to scheduler

        // Time calculations
        pp->remaining_time--; // Decrements by 1 due to being preemptive. Needs constant checks
        current_time++; // Needs to be before if statement for proper calculation

        if (pp->remaining_time == 0)
        {
            pp->completion_time = current_time;
            pp->turnaround_time = pp->completion_time - pp->arrival_time;
            pp->waiting_time = pp->turnaround_time - pp->burst_time;
            pp->is_completed = true;
            completed++;
        }
        
    }
    
    // Display final results
    display_results(ctx, "SRT");
}