/*
 * ===============================================================================
 * FIRST-COME, FIRST-SERVED (FCFS) SCHEDULING ALGORITHM - STUDENT IMPLEMENTATION
 * ===============================================================================
 * 
 * 📁 IMPORTANT: Rename this file to "fcfs.c" for testing and submission
 * 
 * ALGORITHM OVERVIEW:
 * FCFS is a non-preemptive scheduling algorithm that executes processes in the
 * order they arrive. It's the simplest scheduling algorithm to understand and implement.
 * 
 * KEY CONCEPTS:
 * - Non-preemptive: Once a process starts, it runs to completion
 * - Order: Processes execute in arrival time order
 * - Fairness: No process gets special treatment based on execution time
 * - Tie-breaking: When arrival times are equal, use process ID order
 * 
 * ALGORITHM BEHAVIOR:
 * - Sort all processes by arrival time (earliest first)
 * - Execute each process completely before moving to the next
 * - Handle CPU idle time when no process has arrived yet
 * - Calculate waiting time for each process
 * 
 * IMPORTANT FRAMEWORK DETAILS:
 * - Use reset_process_states(ctx) to initialize process states  
 * - Use display_results(ctx, "FCFS") to show final results
 * - Do NOT modify the original ctx->processes array for sorting
 * - Waiting time formula: start_time - arrival_time
 * ===============================================================================
 */

#include "scheduler.h"

/**
 * FCFS Scheduling Implementation
 * 
 * @param ctx - Scheduler context containing process information
 * 
 * ALGORITHM REQUIREMENTS:
 * 1. Reset all process states to initial values
 * 2. Sort processes by arrival time (handle ties with process ID)
 * 3. Execute processes in sorted order without preemption
 * 4. Calculate waiting time for each process
 * 5. Display results using the framework function
 * 
 * SIMULATION APPROACH:
 * - Create a working copy of processes for sorting operations
 * - Execute processes in chronological order of arrival
 * - Track total elapsed time as processes complete
 * - Handle gaps when CPU waits for next process to arrive
 */
void fcfs_scheduling(SchedulerContext *ctx)
{
    // Reset all processes to initial state
    reset_process_states(ctx);

    /* ================================================================
     * YOUR IMPLEMENTATION HERE
     * 
     * DESIGN CONSIDERATIONS:
     * 
     * 1. Data Management:
     *    - How will you sort processes without modifying the original array?
     *    - What sorting criteria should you use for tie-breaking?
     *    - How will you match sorted processes back to original positions?
     * 
     * 2. Process Ordering:
     *    - What makes one process come "before" another?
     *    - How do you handle processes with identical arrival times?
     *    - Which process should execute first in case of ties?
     * 
     * 3. Execution Logic:
     *    - When should a process start executing?
     *    - What happens if no process is ready when CPU becomes idle?
     *    - How do you calculate when each process finishes?
     * 
     * 4. Time Calculations:
     *    - How long does each process wait before starting?
     *    - How do you account for CPU idle periods?
     *    - Where do you store the calculated waiting times?
     * 
     * FRAMEWORK HINTS:
     * - Create a local array copy for sorting operations
     * - Use any sorting algorithm you're comfortable with
     * - Update waiting_time field in the original ctx->processes array
     * - Ensure waiting times are never negative
     * 
     * DEBUGGING TIPS:
     * - Test with processes that all arrive at time 0
     * - Verify sorting works correctly with tied arrival times
     * - Check that CPU idle time is handled properly
     * ================================================================ */
     
    // Generate the copy Array 
    Process sorted[ctx->num_processes];
    for (int i = 0; i <ctx->num_processes; i++) 
    {
        sorted[i] = ctx->processes[i];
    }

    // Sort the Copied Array - Bubble sort based on Arrival time and PID
    // For FCFS, arrival time is checked first, then sorted based on PID if arrival time equal
    for (int i = 0; i < ctx->num_processes - 1; i++)
    {
        for (int j = 0; j < ctx->num_processes - i - 1; j++) 
        {
            // Tie-breaking logic
            if (sorted[j].arrival_time > sorted[j+1].arrival_time ||
                 
                sorted[j].arrival_time == sorted[j+1].arrival_time && 
                sorted[j].pid > sorted[j+1].pid)
            {
                // Update order
                Process temp = sorted[j+1];
                sorted[j+1] = sorted[j];
                sorted[j] = temp;
            }
        }
    }

    // Simulation
    int current_time = 0;
    for (int i = 0; i < ctx->num_processes; i++)
    {
        Process * pp = &sorted[i];

        // CPU waits for process to arrive
        if (current_time < pp->arrival_time)
            current_time = pp->arrival_time;

        // Time calculations
        pp->completion_time = current_time + pp->burst_time;
        pp->turnaround_time = pp->completion_time - pp->arrival_time;
        pp->waiting_time = pp->turnaround_time - pp->burst_time;

        // Simulates Process Finishing | Updates current time
        current_time += pp->burst_time;

        for (int i = 0; i < ctx->num_processes; i++)
        {
            if (ctx->processes[i].pid == pp->pid)
            {
                // Required outputs for expected_output.txt
                ctx->processes[i].completion_time = pp->completion_time;
                ctx->processes[i].turnaround_time = pp->turnaround_time;
                ctx->processes[i].waiting_time = pp->waiting_time;
            }
        }
    }
    // Display final results
    display_results(ctx, "FCFS");
}