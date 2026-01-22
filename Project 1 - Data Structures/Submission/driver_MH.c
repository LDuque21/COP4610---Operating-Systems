#include "a1_header.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define LINE_LENGTH 100

/**************************************************************************        
               DO NOT modify this driver code at all
**************************************************************************/

void trim(char *str) {
    char *end;
    while (isspace((unsigned char)*str)) str++;
    if (*str == 0) return;
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;
    *(end + 1) = 0;
}

// Convert string to uppercase
void to_uppercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper((unsigned char)str[i]);
    }
}

// Function to print heap elements in the required format
void print_heap_elements(MinHeap* heap) {
    if (heap->size == 0) {
        printf("Heap empty: Yes\n");
        return;
    }
    printf("Heap elements (Index[i], Value[v], Priority[p]): ");
    for (int i = 0; i < heap->size; i++) {
        printf("i->[%d] v->%d, p->%d; ", i, heap->data[i].value, heap->data[i].priority);
    }
    printf("\n");
}

int main() {       
    printf("Min-heap MAXSIZE: %d\n", MAX_SIZE);

    MinHeap heap;
    heap.size = 0;

    FILE *file = fopen("TESTCASES.txt", "r");
    if (!file) {
        perror("Error opening test_cases.txt");
        return 1;
    }

    char line[LINE_LENGTH];
    char uppercase_line[LINE_LENGTH];
    
    while (fgets(line, sizeof(line), file)) {
        trim(line);
        
        // Skip comments, lines with '+' or blank lines
        if (line[0] == '/' || line[0] == '+' || line[0] == '\0')
            continue;
        
        // Create uppercase version for case comparison
        strcpy(uppercase_line, line);
        to_uppercase(uppercase_line);
        
        /**************************************************************************
                            TESTING Min-Heap Operations
        **************************************************************************/
        if (strncmp(uppercase_line, "INSERT_ELEMENT", 14) == 0) {
            int val, priority;
            sscanf(line + 15, "%d %d", &val, &priority);
            HeapNode node = {val, priority};
            insert_element(&heap, node);
            printf("Inserted element: value=%d, priority=%d\n", val, priority);
        } 
        else if (strncmp(uppercase_line, "EXTRACT_MIN", 11) == 0) {
            if (heap.size == 0) {
                printf("Error: Heap Empty\n");
            } else {
                HeapNode min = extract_min(&heap);
                printf("Extracted min: value=%d, priority=%d\n", min.value, min.priority);
            }
        } 
        else if (strncmp(uppercase_line, "PEEK_HEAP", 9) == 0) {
            if (heap.size == 0) {
                printf("Error: Heap Empty\n");
            } else {
                HeapNode min = peek_heap(&heap);
                printf("Top of heap: value=%d, priority=%d\n", min.value, min.priority);
            }
        } 
        else if (strncmp(uppercase_line, "DECREASE_KEY", 12) == 0) {
            int index, new_priority;
            sscanf(line + 13, "%d %d", &index, &new_priority);
            decrease_key(&heap, index, new_priority);
            printf("Decreased priority of element at index %d to %d\n", index, new_priority);
        } 
        else if (strncmp(uppercase_line, "REMOVE_ELEMENT", 14) == 0) {
            int index;
            sscanf(line + 15, "%d", &index);
            remove_element(&heap, index);
            printf("Removed element at index %d\n", index);
        }
        else if (strncmp(uppercase_line, "IS_HEAP_EMPTY", 13) == 0) {
             printf("Heap empty: %s\n", is_heap_empty(&heap) ? "Yes" : "No");
        } 
        else if (strncmp(uppercase_line, "LIST_HEAP_ELEMENTS", 18) == 0) {
            print_heap_elements(&heap);  // Print elements in the desired format
        }   
        else {
            printf("Unknown command: %s\n", line);
        }
    }

    fclose(file);    
    return 0;
}
