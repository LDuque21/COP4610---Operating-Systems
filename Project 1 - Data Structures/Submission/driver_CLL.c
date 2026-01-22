#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "a1_header.h"  // Include your header for structure and prototypes

#define LINE_LENGTH 100

// Function to trim whitespace from strings
void trim(char *str) {
    char *end;
    while (isspace((unsigned char)*str)) str++;
    if (*str == 0) return;
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;
    *(end + 1) = 0;
}

// Function to convert string to uppercase
void to_uppercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper((unsigned char)str[i]);
    }
}

int main() {
    Node *list_head = NULL; // Initialize the head of the circular linked list

    FILE *file = fopen("TESTCASES.txt", "r");
    if (!file) {
        perror("Error opening test_cases.txt");
        return 1;
    }

    char line[LINE_LENGTH];
    char uppercase_line[LINE_LENGTH];

    while (fgets(line, sizeof(line), file)) {
        trim(line);  // Clean the input line

        // Skip comments, lines with '+' or blank lines
        if (line[0] == '/' || line[0] == '+' || line[0] == '\0')
            continue;

        // Create uppercase version for case-insensitive comparison
        strcpy(uppercase_line, line);
        to_uppercase(uppercase_line);

        /**************************************************************************
                        TESTING Circular Linked List Operations
        **************************************************************************/

        // Insert node into the circular linked list
        if (strncmp(uppercase_line, "INSERT_NODE", 11) == 0) {
            int val;
            sscanf(line + 12, "%d", &val);
            Node *node = create_node(val);
            list_head = insert_node(list_head, node);
            printf("Node inserted is: %d\n", val);
        }

        // Delete node with the specified value
        else if (strncmp(uppercase_line, "DELETE_NODE", 11) == 0) {
            int key;
            sscanf(line + 12, "%d", &key);
            list_head = delete_node(list_head, key);
            printf("Node deleted is: %d\n", key);
        }

        // Search for a node by value
        else if (strncmp(uppercase_line, "SEARCH_NODE", 11) == 0) {
            int key;
            sscanf(line + 12, "%d", &key);
            Node *found = search_node(list_head, key);
            printf("Node %d %s\n", key, found ? "found" : "not found");
        }

        // Iterate and print all nodes in the list
        else if (strncmp(uppercase_line, "ITERATE_LIST", 12) == 0) {
            if (is_list_empty(list_head)) {
                printf("List is empty\n");
            } else {
                printf("List nodes are: ");
                iterate_list(list_head);
                printf("\n");
            }
        }

        // Check if the list is empty
        else if (strncmp(uppercase_line, "IS_LIST_EMPTY", 13) == 0) {
            printf("List empty: %s\n", is_list_empty(list_head) ? "Yes" : "No");
        }

        // Free all nodes in the list
        else if (strncmp(uppercase_line, "FREE_LIST", 9) == 0) {
            if (free_list(list_head) == -1)
                printf("List is already empty\n");
            else    
                printf("List has been emptied\n");
            list_head = NULL;  // Reset list_head after freeing
        }
    }

    fclose(file);    
    return 0;
}
