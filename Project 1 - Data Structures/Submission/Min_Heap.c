// Min-Heap  - Skeleton file
// See a1_header.h for structure and prototype definitions

#include "a1_header.h"
#include<stdio.h>
#include <stdlib.h>

/**
 * insert_element - Insert a new element into the min-heap
 * @param heap: Pointer to the MinHeap structure
 * @param element: The HeapNode to insert
 * @return: Simply return if the Heap is full
 */
void insert_element(MinHeap* heap, HeapNode element) {
    /* TODO: Add the element to the end and bubble up to maintain heap property */
    if (heap->size >= MAX_SIZE) {
        return; // Heap is full, cannot insert new element
    }

    int i = heap->size; // Find the next available index
    heap->data[i].value = element.value; // Store the value
    heap->data[i].priority = element.priority; // Store the priority
    heap->size++; // Increment the size of the heap

    while(i > 0 && heap->data[i].priority < heap->data[(i - 1) / 2].priority) { // Bubble up the new element
        // Swap with parent if the new element has a lower priority
        HeapNode temp = heap->data[i];
        heap->data[i] = heap->data[(i - 1) / 2];
        heap->data[(i - 1) / 2] = temp;
        
        i = (i - 1) / 2; 
    }
}

/**
 * remove_element - Remove an element at index i from the min-heap
 * @param heap: Pointer to the MinHeap structure
 * @param i: Index of the element to remove
 */
void remove_element(MinHeap* heap, int i) {
    /* TODO: Decrease the priority to INT_MIN, then extract the min */
    if (i < 0 || i >= heap->size) {
        return; // Invalid index
    }
    heap->data[i].priority = 0; // Set priority to 0
    
    while (i > 0 && heap->data[i].priority < heap->data[(i - 1) / 2].priority) { // Bubble up the element to maintain heap property
        // Swap with parent if the new element has a lower priority
        HeapNode temp = heap->data[i];
        heap->data[i] = heap->data[(i - 1) / 2];
        heap->data[(i - 1) / 2] = temp;
        
        i = (i - 1) / 2; 
    }
    extract_min(heap); // Extract the minimum element to remove it from the heap
}

/**
 * extract_min - Extract and return the element with minimum priority
 * @param heap: Pointer to the MinHeap structure
 * @return: HeapNode with the minimum priority
 */
HeapNode extract_min(MinHeap* heap) {
// TODO: Check whether Heap empty
    if (heap -> size  == 0) { // Is Heap is empty?
        // Return an empty node or handle the error as needed
        HeapNode empty_node = {0, 0}; 
        return empty_node; 
    }
    HeapNode min_node = heap->data[0]; // Store the minimum node (root of the heap)
    
    // Replace the root with the last element and decrease the size
    heap->data[0] = heap->data[heap->size - 1];
    heap->size--; 

    min_heapify(heap, 0); // Restore the heap property starting from the root

    return min_node; // Return the extracted minimum node
}

/**
 * peek_heap - Return the element with the lowest priority without removing it
 * @param heap: Pointer to the MinHeap structure
 * @return: HeapNode at the top of the heap
 */
HeapNode peek_heap(MinHeap* heap) {
    // TODO: Check whether Heap empty
    if (heap->size == 0) {
        HeapNode empty_node = {0, 0}; 
        return empty_node; // Return an empty node or handle the error as needed
    }
    return heap->data[0]; // Return the root node (minimum element) without removing it
}

/**
 * decrease_key - Decrease the priority of a node and maintain heap order
 * @param heap: Pointer to the MinHeap structure
 * @param i: Index of the element to update
 * @param new_priority: The new, lower priority value
 */
void decrease_key(MinHeap* heap, int i, int new_priority) {
    /* TODO: Update the priority and bubble up */
    if (i < 0 || i >= heap->size) {
        return; // Invalid index
    }

    heap ->data[i].priority = new_priority; // Update the priority of the node

    while(i > 0 && heap->data[i].priority < heap->data[(i - 1) / 2].priority) { // Bubble up the node to maintain heap property
        // Swap with parent if the new priority is lower than the parent's priority
        HeapNode temp = heap->data[i];
        heap->data[i] = heap->data[(i - 1) / 2];
        heap->data[(i - 1) / 2] = temp;
        
        i = (i - 1) / 2;
    }
}

/**
 * min_heapify - Restore heap property from index i downward
 * @param heap: Pointer to the MinHeap structure
 * @param i: Index from where to start heapifying down
 */
void min_heapify(MinHeap* heap, int i) {
    /* TODO: Compare with children and push down recursively */
    int left = 2 * i + 1; // Left child index
    int right = 2 * i + 2; // Right child index
    int smallest = i; // Assume current node is the smallest

    if (left < heap->size && heap->data[left].priority < heap->data[smallest].priority) {
        smallest = left; // Left child has a smaller priority than the current smallest
    }
    if (right < heap->size && heap->data[right].priority < heap->data[smallest].priority) {
        smallest = right; // Right child has a smaller priority than the current smallest
    }
    if (smallest != i) {
        HeapNode temp = heap->data[i]; // Store the current node temporarily
        heap->data[i] = heap->data[smallest]; // Swap the current node with the smallest child
        heap->data[smallest] = temp; // Swap the smallest child with the current node

        min_heapify(heap, smallest); // Recursively heapify the affected subtree
    }
}

/**
 * is_heap_empty - Checks if the heap is empty
 * @param heap Pointer to the MinHeap structure
 * @return: 1 if the heap is empty, 0 otherwise
 */
int is_heap_empty(MinHeap* heap) {
   /* TODO: Return whether heap is is zero or not */
    return (heap->size == 0);
}

/**
 * Prints all elements in the min heap along with their priorities and indices
 * @param heap Pointer to the MinHeap structure
 * @return: -1 if error, 0 if heap is empty, or the number of elements printed
 */
int list_heap_elements(MinHeap* heap) {    
    // TODO: Loop through all elements and print each one with its index, value and priority
    if (heap->size == 0) { // Heap is empty
        return 0; 
    }
    printf("Heap elements (index: value, priority): "); 
    for (int i = 0; i < heap->size; i++) { // loop through all elements
    // Print each element with its index, value, and priority
        printf("%d: %d, %d\n", i, heap->data[i].value, heap->data[i].priority);
    }
    return heap->size;   
}