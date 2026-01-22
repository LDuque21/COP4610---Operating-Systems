#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "a1_header.h"  // Include the header file to access the CircularQueue functions

#define LINE_LENGTH 100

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

int main() {       
    printf("Circular Queue MAXSIZE: %d\n", MAX_SIZE);

    CircularQueue q;
    init_queue(&q);  // Initialize the CircularQueue

    FILE *file = fopen("TESTCASES.txt", "r");
    if (!file) {
        perror("Error opening test_cases.txt");
        return 1;
    }

    char line[LINE_LENGTH];
    char uppercase_line[LINE_LENGTH];

    while (fgets(line, sizeof(line), file)) {
        trim(line);
        
        // Skip comments, line with '+' or blank lines
        if (line[0] == '/' || line[0] == '+' || line[0] == '\0')
            continue;
        
        // Create uppercase version for case comparison
        strcpy(uppercase_line, line);
        to_uppercase(uppercase_line);

        /**************************************************************************
                           TESTING Circular Queue Operations
        **************************************************************************/    
        if (strncmp(uppercase_line, "ENQUEUE", 7) == 0) {
            int val;
            sscanf(line + 8, "%d", &val);
            if (enqueue(&q, val) == -1)
                printf("Error: Queue Full\n");
            else
                printf("Enqueued: %d\n", val);                
        } 
        else if (strncmp(uppercase_line, "DEQUEUE", 7) == 0) {
            int result = dequeue(&q);
            if (result == -1)
                printf("Error: Queue Empty\n");
            else
                printf("Dequeued: %d\n", result);
        } 
        else if (strncmp(uppercase_line, "PEEK_QUEUE", 10) == 0) {
            int result = peek_queue(&q);
            if(result == -1)
                printf("Error: Queue Empty\n");
            else 
                printf("Front of queue: %d\n", result);
        } 
        else if (strncmp(uppercase_line, "IS_QUEUE_EMPTY", 14) == 0) {
            printf("Queue empty: %s\n", is_queue_empty(&q) ? "Yes" : "No");
        } 
        else if (strncmp(uppercase_line, "IS_QUEUE_FULL", 13) == 0) {
            printf("Queue full: %s\n", is_queue_full(&q) ? "Yes" : "No");
        } 
        else if (strncmp(uppercase_line, "QUEUE_SIZE", 10) == 0) {
            printf("Queue size: %d\n", queue_size(&q));        
        }
        else if (strncmp(uppercase_line, "LIST_QUEUE_ELEMENTS", 19) == 0) {
            int result = list_queue_elements(&q);
            if (result == -1)
                printf("Error: Queue Empty\n");                         
        }   
    }

    fclose(file);    
    return 0;
}
