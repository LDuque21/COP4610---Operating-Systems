#include <stdio.h>
// Circular Queue (FIFO) - Skeleton file
// See a1_header.h for structure and prototype definitions

#include "a1_header.h"

/**
 * init_queue - Initialize a new circular queue
 * @param queue: Pointer to the CircularQueue structure to initialize
 */
void init_queue(CircularQueue* queue) {
    // TODO: Initialize (front = rear = -1) to indicate empty state. 
    //       Initialize (count = 0) to make number of elements zero initially
    queue -> front = -1;
    queue -> rear = -1;
    queue -> count = 0; 
}

/**
 * is_queue_empty - Check if the queue is empty
 * @param queue: Pointer to the queue
 * @return: 1 if empty, 0 otherwise
 */
int is_queue_empty(CircularQueue* queue) {
    // TODO: Return 1 if queue is empty   
    return (queue -> count == 0);
}

/**
 * is_queue_full - Check if the queue is full
 * @param queue: Pointer to the queue
 * @return: 1 if full, 0 otherwise
 */
int is_queue_full(CircularQueue* queue) {
    // TODO: Return 1 if queue is full using circular condition    
    return (queue -> count == MAX_SIZE);
}

/**
 * enqueue - Add an element to the front of the queue
 * @param queue: Pointer to the queue
 * @param element: Element to add
 * @return: 0 on success, -1 if queue is full
 */
int enqueue(CircularQueue* queue, int element) {
    // TODO: Add an element to the front of the queue
    if (is_queue_full(queue) == 1) {
        return -1; // Queue is full, cannot enqueue
    }
    if (is_queue_empty(queue) == 1) {
        queue -> front = 0; // Set front to 0 if queue was empty
    }
    queue -> count++; // Increment the count of elements in the queue
    queue -> rear = (queue -> rear + 1) % MAX_SIZE; // % MAX_SIZE ensures circular 
    queue -> data[queue -> rear] = element; // Add element at the rear index
    return 0;
}

/**
 * dequeue - Remove and return the front element of the queue
 * @param queue: Pointer to the queue
 * @return: front element on success, -1 if queue is empty
 */
int dequeue(CircularQueue* queue) {
    // TODO: Remove and return the front element of the queue 
    if (is_queue_empty(queue) == 1) {
        return -1; // Queue is empty, cannot dequeue
    }
    int front = queue -> data[queue -> front]; // Get the front element
    queue -> front = (queue -> front + 1) % MAX_SIZE; // Update front index circularly
    queue -> count--; // Decrement the count of elements in the queue

    if (queue -> count == 0) { // If queue is now empty, reset front and rear
        // Reset front and rear to -1 to indicate empty state
        queue -> front = -1; 
        queue -> rear = -1; 
    }

    return front; // Return the front element that was dequeued
}

/**
 * peek_queue - Return the front element without removing it
 * @param queue: Pointer to the queue
 * @return: Front element if not empty, -1 if queue is empty
 */
int peek_queue(CircularQueue* queue) {
    // TODO: Return the front element without removing it
    if (is_queue_empty(queue) == 1) {
        return -1; // Queue is empty, cannot peek
    }

    return queue -> data[queue -> front]; // Return the front element without removing it
}

/**
 * queue_size - Return the number of elements in the queue
 * @param queue: Pointer to the queue
 * @return: Number of elements in queue
 */
int queue_size(CircularQueue* queue) {
    // TODO: Calculate queue size accounting for circular wrap-around
    return queue -> count;   
}

/**
 * list_queue_size - Prints all elements in the queue from front to rear
 * @param queue: Pointer to the Queue
 * @return: -1 if queue is empty, 0 otherwise after listing elements
 */
int list_queue_elements(CircularQueue* queue) {
   // TODO: List the elements if stack is not empty 
   if (is_queue_empty(queue) == 1) {
         return -1; // Queue is empty
   }

    printf("Queue elements from front to rear: ");
   for (int i = 0; i < queue -> count; i++) { // Loop through the queue
        // Calculate the index using circular logic
        int index = (queue -> front + i) % MAX_SIZE; 
        printf("%d ", queue -> data[index]); 
   }
   printf("\n");
   return 0; // Successfully listed elements
}
