/*
 * ===============================================================================
 * PRIORITY SCHEDULING - NON-PREEMPTIVE ALGORITHM - STUDENT IMPLEMENTATION
 * ===============================================================================
 * 
 * 📁 IMPORTANT: Rename this file to "priority_np.c" for testing and submission
 * 
 * ALGORITHM OVERVIEW:
 * Priority scheduling selects processes based on their priority values rather
 * than arrival time or execution time.
 * 
 * KEY CONCEPTS:
 * - Non-preemptive: Once selected, process runs to completion
 * - Selection Criteria: Highest priority (lowest priority number) among ready processes
 * - Priority Values: Lower numbers = Higher priority (0 = highest, 5 = lower)
 * - Dynamic: Cannot pre-sort; must choose best process at each decision point
 * 
 * ALGORITHM BEHAVIOR:
 * - At each decision point, examine all processes that have arrived
 * - Select the one with highest priority (lowest priority number)
 * - Execute selected process completely before making next choice
 * - Continue until all processes complete
 * 
 * TIE-BREAKING RULE: Priority value → Arrival time → Process ID
 * 
 * PRIORITY INTERPRETATION:
 * - Priority 0 = Highest priority (most important)
 * - Priority 1 = High priority  
 * - Priority 2 = Medium priority
 * - Priority 3+ = Lower priority
 * 
 * IMPORTANT FRAMEWORK DETAILS:
 * - Use reset_process_states(ctx) to initialize process states
 * - Use display_results(ctx, "PRIORITY_NP") to show final results
 * - This is the ONLY algorithm that uses the priority field from input
 * - Track which processes have completed to avoid re-selection
 * ===============================================================================
 */

#include "scheduler.h"

/**
 * Priority Non-Preemptive Scheduling Implementation
 * 
 * @param ctx - Scheduler context containing process information
 * 
 * ALGORITHM REQUIREMENTS:
 * 1. Reset all process states to initial values
 * 2. Repeatedly select highest priority process among ready processes
 * 3. Execute selected process to completion (non-preemptive)
 * 4. Calculate waiting time when process starts
 * 5. Continue until all processes finish
 * 6. Display results using framework function
 * 
 * SIMULATION APPROACH:
 * - Make scheduling decisions dynamically as time progresses
 * - Consider only processes that have arrived and not yet completed
 * - Apply tie-breaking rules when multiple processes have same priority
 * - Handle CPU idle periods when no process is ready
 */
void priority_non_preemptive_scheduling(SchedulerContext *ctx)
{
    // Reset all processes to initial state
    reset_process_states(ctx);

    /* ================================================================
     * YOUR IMPLEMENTATION HERE
     * 
     * DESIGN CONSIDERATIONS:
     * 
     * 1. Process Selection:
     *    - How do you find the highest priority process among ready processes?
     *    - What makes a process "ready" for execution?
     *    - How do you handle ties in priority values?
     *    - What if no process is currently ready?
     * 
     * 2. Priority Understanding:
     *    - Which priority number represents highest priority?
     *    - How do you compare priority values correctly?
     *    - What are the tie-breaking rules for equal priorities?
     * 
     * 3. State Tracking:
     *    - How do you track which processes have completed?
     *    - How do you know when all processes are finished?
     *    - How do you track total elapsed time in the simulation?
     * 
     * 4. Execution Logic:
     *    - When does the selected process start and finish?
     *    - How do you prevent completed processes from being selected again?
     *    - What happens during CPU idle time?
     * 
     * FRAMEWORK HINTS:
     * - Lower priority numbers indicate higher priority
     * - Track completion status to avoid re-selecting finished processes
     * - Consider all three tie-breaking criteria in order
     * - Update waiting_time field when process begins execution
     * 
     * DEBUGGING TIPS:
     * - Test with processes having different priority values
     * - Verify tie-breaking works with identical priorities
     * - Check that highest priority processes execute first
     * - Ensure priority field is used correctly (lower = higher priority)
     * ================================================================ */
    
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
 
                     (ctx->processes[i].priority < ctx->processes[order_idx].priority) ||
 
                    (ctx->processes[i].priority == ctx->processes[order_idx].priority &&
                         ctx->processes[i].arrival_time < ctx->processes[order_idx].arrival_time) ||
 
                    (ctx->processes[i].priority == ctx->processes[order_idx].priority &&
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
    display_results(ctx, "PRIORITY_NP");
}