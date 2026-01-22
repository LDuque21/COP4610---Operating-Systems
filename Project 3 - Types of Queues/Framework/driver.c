/*
 * ===============================================================================
 * CPU SCHEDULING ALGORITHMS - DRIVER PROGRAM
 * ===============================================================================
 * 
 * Usage: ./scheduler
 * 
 * - This program always reads from "input.txt" and runs all 5 scheduling 
     algorithms, outputting their results.
 * - ❎ Do not modify this file contents! 
 * - This driver output is used by the autograder.
 * - Change the RR time_quantum to try different testcases
 * 
 * ===============================================================================
 */

#include "scheduler.h"

/* ========================================================================================*/
int main()
{
    // Initialize scheduler context
    SchedulerContext ctx;
    init_scheduler_context(&ctx);

    // Read process data from input.txt (fixed filename)
    if (!read_processes_from_file("input.txt", &ctx))
    {
        printf("Error: Could not read 'input.txt' or invalid data format.\n");
        printf("Please ensure 'input.txt' exists in the current directory and follows the correct format.\n");
        return 1;
    }

    // Run all scheduling algorithms in sequence
    
    // 1. First-Come, First-Served (FCFS)
    fcfs_scheduling(&ctx);
    
    // 2. Shortest Job First (SJF) - Non-preemptive
    sjf_non_preemptive_scheduling(&ctx);
    
    // 3. Shortest Remaining Time (SRT) - Preemptive
    srt_preemptive_scheduling(&ctx);
    
    // 4. Round Robin (RR) with quantum = 3    
    round_robin_scheduling(&ctx, 3);
    
    // 5. Priority Scheduling - Non-preemptive
    priority_non_preemptive_scheduling(&ctx);  
    
    return 0;
}