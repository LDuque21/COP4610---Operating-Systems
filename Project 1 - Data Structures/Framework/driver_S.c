#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "a1_header.h"

#define LINE_LENGTH 100

// Trim whitespace from a string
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
    Stack s; // Declare Stack variable
    init_stack(&s); // Initialize the stack

    FILE *file = fopen("TESTCASES.txt", "r");
    if (!file) {
        perror("Error opening test_cases.txt");
        return 1;
    }

    char line[LINE_LENGTH];
    char uppercase_line[LINE_LENGTH];

    // Process each line in the test cases file
    while (fgets(line, sizeof(line), file)) {
        trim(line);

        // Skip comments, line with '+' or blank lines
        if (line[0] == '/' || line[0] == '+' || line[0] == '\0') continue;

        // Convert line to uppercase for case comparison
        strcpy(uppercase_line, line);
        to_uppercase(uppercase_line);

        // Test Stack Operations
        if (strncmp(uppercase_line, "PUSH", 4) == 0) {
            int val;
            sscanf(line + 5, "%d", &val);
            if (push(&s, val) == -1)
                printf("Error: Stack Overflow\n");
            else          
                printf("Pushed into stack: %d\n", val);
        } 
        else if (strncmp(uppercase_line, "POP", 3) == 0) {
            int result = pop(&s);
            if (result == -1)
                printf("Error: Stack Empty\n");
            else
                printf("Popped from stack: %d\n", result);
        } 
        else if (strncmp(uppercase_line, "PEEK_STACK", 10) == 0) {
            int result = peek_stack(&s);
            if (result == -1)
                printf("Error: Stack Empty\n");
            else
                printf("Top of stack: %d\n", result);
        } 
        else if (strncmp(uppercase_line, "IS_STACK_EMPTY", 14) == 0) {
            printf("Stack empty: %s\n", is_stack_empty(&s) ? "Yes" : "No");
        } 
        else if (strncmp(uppercase_line, "IS_STACK_FULL", 13) == 0) {
            printf("Stack full: %s\n", is_stack_full(&s) ? "Yes" : "No");
        } 
        else if (strncmp(uppercase_line, "STACK_SIZE", 10) == 0) {
            printf("Stack size: %d\n", stack_size(&s));
        }
        else if (strncmp(uppercase_line, "LIST_STACK_ELEMENTS", 19) == 0) {
            int result = list_stack_elements(&s);
            if (result == -1)
                printf("Error: Stack Empty\n");
        } 
    }

    fclose(file);
    return 0;
}
