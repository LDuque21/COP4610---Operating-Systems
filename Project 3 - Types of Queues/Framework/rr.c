/*
 * ===============================================================================
 * ROUND ROBIN (RR) SCHEDULING ALGORITHM - STUDENT IMPLEMENTATION
 * ===============================================================================
 * 
 * 📁 IMPORTANT: Rename this file to "rr.c" for testing and submission
 * 
 * ALGORITHM OVERVIEW:
 * Round Robin is a preemptive scheduling algorithm that allocates CPU time
 * in fixed time slices (quantum) to processes in a cyclic manner.
 * 
 * KEY CONCEPTS:
 * - Time Quantum: Maximum CPU time a process can use in one turn
 * - Preemption: Process is interrupted when quantum expires
 * - Fairness: All processes get equal opportunities in cyclic order
 * - Array Order: Processes are examined in array index order (0, 1, 2, ...)
 * 
 * ALGORITHM BEHAVIOR:
 * - Cycle through all processes in array order repeatedly
 * - Give each ready process CPU time up to the quantum limit
 * - If process finishes early, move to next process immediately  
 * - If quantum expires, preempt and continue to next process
 * - Continue cycling until all processes complete
 * 
 * IMPORTANT FRAMEWORK DETAILS:
 * - Use reset_process_states(ctx) to initialize process states
 * - Use display_results(ctx, "RR") to show final results
 * - Process struct has: remaining_time, completion_time, waiting_time fields
 * - Check processes[i].arrival_time to see when process arrives
 * - Waiting time formula: completion_time - arrival_time - burst_time
 * ===============================================================================
 */

#include "scheduler.h"

/**
 * Round Robin Scheduling Implementation
 * 
 * @param ctx - Scheduler context containing process information
 * @param time_quantum - Maximum CPU time per process turn (typically 3)
 * 
 * ALGORITHM REQUIREMENTS:
 * 1. Validate that time_quantum is positive
 * 2. Reset all process states to initial values
 * 3. Simulate round-robin scheduling behavior
 * 4. Calculate completion_time for each process when it finishes
 * 5. Calculate waiting_time using the provided formula
 * 6. Display results using the framework function
 * 
 * SIMULATION APPROACH:
 * - Keep track of how much total time has passed in the simulation
 * - Know which processes have finished executing completely
 * - Repeatedly go through all processes in array order until none remain
 * - Account for time when CPU has nothing to do
 */
void round_robin_scheduling(SchedulerContext *ctx, int time_quantum)
{
    // TODO: Validate input parameter
    
    
    // Reset all processes to initial state
    reset_process_states(ctx);
    
    /* ================================================================
     * YOUR IMPLEMENTATION HERE
     * 
     * DESIGN CONSIDERATIONS:
     * 
     * 1. State Tracking:
     *    - How will you keep track of total elapsed time?
     *    - How will you know when all processes are finished?
     *    - How will you prevent finished processes from running again?
     * 
     * 2. Process Selection:
     *    - What makes a process "ready" for execution?
     *    - In what order should you examine processes?
     *    - What happens if no process is ready right now?
     * 
     * 3. Execution Logic:
     *    - How much time should a process execute?
     *    - When does a process complete?
     *    - How do you advance the total elapsed time?
     * 
     * 4. Completion Handling:
     *    - What values need to be calculated when a process finishes?
     *    - How do you prevent a completed process from running again?
     * 
     * FRAMEWORK HINTS:
     * - Use ctx->processes[i].remaining_time to track execution progress
     * - Set ctx->processes[i].completion_time when process finishes
     * - Calculate ctx->processes[i].waiting_time using the standard formula
     * - Use ctx->num_processes to know how many processes exist
     * - Use min_value(a, b) helper function if needed
     * 
     * DEBUGGING TIPS:
     * - Test with simple cases first (1 process, 2 processes)
     * - Verify your logic handles processes arriving at different times
     * - Check that waiting time is never negative
     * - Ensure all processes eventually complete
     * ================================================================ */
    
    int current_time = 0;
    int completed = 0;
    int time_remaining = 0; // Either remaining time or quantum, whichever smaller
    int updated; // Boolean to check if current time should be updated
 
    while (completed < ctx->num_processes)
    {    
        updated = 0; // Check to make sure current_time is not 0 always

        for(int i = 0; i < ctx->num_processes; i++)
        {
            Process *pp = &ctx->processes[i]; // Pointer to scheduler

            if (!pp->is_completed && pp->arrival_time <= current_time) 
            {
                time_remaining = min_value(pp->remaining_time, time_quantum); 
                pp->remaining_time -= time_remaining; // Adds the proper amount: Quantum can be too big
                current_time += time_remaining;
                updated = 1; // Ensures current_time is not incremented if updated here
            }
            else
                continue;
            
            // Time calculations    
            if (pp->remaining_time <= 0)
            {
                pp->completion_time = current_time;
                pp->turnaround_time = pp->completion_time - pp->arrival_time;
                pp->waiting_time = pp->turnaround_time - pp->burst_time;
                pp->is_completed = true;
                completed++;
            } 
        }
        if (updated == 0)
            current_time++; // Adds 1 to current time if not updated with current time
    }

    // Display final results
    display_results(ctx, "RR");
}