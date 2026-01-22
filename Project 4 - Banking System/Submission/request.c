/*****************************************************************************************************************************************
 * File: request_skeleton.c
 *
 * Purpose:
 * Student implementation of thread_resource_request() function for Banker's Algorithm.
 * This function processes resource allocation and deallocation requests.
 *
 *****************************************************************************************************************************************/

#include "banker_header.h"
#include <stdlib.h>

/* =======================================================================================================================================*/
/**
 * Process a resource request from a thread
 * 
 * Algorithm:
 * 1. Validate thread_id bounds
 * 2. Handle resource requests (positive = allocate, negative = release):
 *    a. For allocation: Check if request <= need (don't exceed remaining need)
 *       For release: Check if thread has enough allocated resources
 *    b. Check if request <= available (resources must be available)
 * 3. Temporarily apply the changes:
 *    a. Update available resources: available[j] -= request[j]
 *    b. Update allocation: allocation[thread_id][j] += request[j]
 *    c. Update need: need[thread_id][j] -= request[j]
 * 4. Check if resulting state is safe using is_safe_state()
 * 5. If safe, keep allocation; if unsafe, rollback and deny
 * 
 * @param thread_id: ID of the requesting thread (0 to n-1)
 * @param request: Array of requested resources (positive = allocate, negative = release)
 * @param allocation: Current allocation matrix (may be modified)
 * @param need: Need matrix (may be modified)
 * @param available: Available resources array (may be modified)
 * @param n: Number of threads
 * @param m: Number of resources
 * @return: true if request is granted, false if denied
 */
 bool thread_resource_request(int thread_id, int request[], 
    int allocation[][MAX_RESOURCES], 
    int need[][MAX_RESOURCES], 
    int available[], int n, int m) {

    // Step 1: Validate thread_id
    // Ensure thread_id is within valid range
    if (thread_id < 0 || thread_id >= n) 
    {
    return false;
    }

    // Step 2: Validate request
    for (int j = 0; j < m; j++) 
    {
        if (request[j] > 0) 
        {
            // Check if request exceeds need or available resources
            if (request[j] > need[thread_id][j] || request[j] > available[j]) 
            {
                return false;
            }
        } 
        else if (request[j] < 0) 
        {
            // This is a release request
            // Check if request exceeds allocated resources
            if (abs(request[j]) > allocation[thread_id][j]) 
            {
                return false;
            }
        }
    }

    // Step 3: Create backups | Used if unsafe
    // Not used if state is safe after request
    int backup_available[MAX_RESOURCES];
    int backup_allocation[MAX_RESOURCES];
    int backup_need[MAX_RESOURCES];

    // Backup current state before applying the request
    for (int j = 0; j < m; j++) 
    {
        backup_available[j] = available[j];
        backup_allocation[j] = allocation[thread_id][j];
        backup_need[j] = need[thread_id][j];
    }

    // Step 4: Apply the request
    for (int j = 0; j < m; j++) 
    {
        available[j] -= request[j];
        allocation[thread_id][j] += request[j];
        need[thread_id][j] -= request[j];
    }

    // Step 5: Check safety only if it's an allocation
    int safe_sequence[MAX_THREADS];
    // Check if the new state is safe
    if (!is_safe_state(allocation, need, available, safe_sequence, n, m)) 
    {
        // Undo the changes if unsafe
        for (int j = 0; j < m; j++) {
            available[j] = backup_available[j];
            allocation[thread_id][j] = backup_allocation[j];
            need[thread_id][j] = backup_need[j];
        }
            return false;
    }
    // Step 6: Safe state — keep changes
    return true;
}