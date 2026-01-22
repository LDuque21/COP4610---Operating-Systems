// Circular Linked List - Skeleton file
// See a1_header.h for structure and prototype definitions

#include "a1_header.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * create_node - Allocate and initialize a new node
 * @param data: Value to store in the new node
 * @return: Pointer to the newly created node, EXIT application otherwise
 */
Node* create_node(int data) {
    // TODO: Allocate and initialize node
    Node* new_node = (Node*)malloc(sizeof(Node)); // Allocate memory for the new node
    // Check if memory allocation was successful
    if (new_node == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    new_node->data = data; // Set the data value
    new_node->next = new_node; // Point to self for circular
    return new_node; // Return the new node pointer
}

/**
 * is_list_empty - Check if the list is empty
 * @param head: Pointer to head of list
 * @return: 1 if empty, 0 otherwise
 */
int is_list_empty(Node* head) {
    // TODO: Return whether head is NULL
    return (head == NULL); // List is empty if head is NULL
}

/**
 * insert_node - Insert node into circular list
 * @param head: Current head of list
 * @param new_node: Node to insert
 * @return: New head of the list
 */
Node* insert_node(Node* head, Node* new_node) {
    // TODO: Insert node into circular list
    if (is_list_empty(head)) {
        new_node -> next = new_node;  // Point to itself for circular structure
        return new_node; // New head of the list
    }
    Node* temp = head; // Start at the head of the list
    // Traverse to the end of the list
    while (temp -> next != head) {
        temp = temp -> next;
    }
    temp -> next = new_node; // Link the last node to the new node
    new_node -> next = head; // Link the new node to the head to maintain circular structure

    return head; // Return the original head of the list
}

/**
 * delete_node - Delete a node by key
 * @param head: Head of list
 * @param key: Data value to remove
 * @return: New head of the list if it originally had two or more nodes.
 *          Returns NULL if the list was empty or had only one node (which is deleted).
 */
 Node* delete_node(Node* head, int key) {
    if (is_list_empty(head)) {
        return NULL;  // List is empty, nothing to delete
    }

    Node* current = head; // Start at the head of the list
    Node* previous = NULL; // Pointer to keep track of the previous node

    if (current->data == key && current->next == head) {
        free(current);  // If the only node matches the key, free it and return NULL
        return NULL;  // List is now empty
    }

    do { // Loop through the circular list
        // Check if the current node's data matches the key
        if (current->data == key) {
            if (previous == NULL) {   // If the node to delete is the head
                Node* tail = head;
                while (tail->next != head) {   // Find the tail node
                    tail = tail->next;
                }
                tail->next = current->next;  // Link tail to the next node
                head = current->next;  // Update head to the next node
            } else {
                previous->next = current->next;  // Link previous node to the next node of current
            }
            free(current);  // Free the current node
            return head; // Return the head of the list
        }
        previous = current; // Move previous to current
        current = current->next; // Move to the next node
    } while (current != head);  
    return head;  // Key not found, return original head
}


/**
 * search_node - Search for a node by key
 * @param head: Head of list
 * @param key: Data value to find
 * @return: Pointer to matching node or NULL if key not found or list is empty
 */
Node* search_node(Node* head, int key) {
    // TODO: Search circular list for key
    if (is_list_empty(head)) {
        return NULL; // List is empty, nothing to search
    }
    Node* current = head; // Start at the head of the list
    // Loop through the circular list
    do {
        if (current->data == key) {
            return current; // Key found
        }
        current = current->next; // Move to the next node
    } while (current != head);
    return NULL; // Key not found, return NULL
}

/**
 * iterate_list - Traverse and print all nodes
 * @param head: Head of list
 * @return: -1 if list is empty, 0 otherwise
 */
int iterate_list(Node* head) {
    // TODO: Loop through and print each node's data
    if (is_list_empty(head)) {
        return -1; // List is empty
    }
    Node* current = head;
    do { // Loop through the circular list
        // Print the current node's data
        printf("%d ", current->data);
        current = current->next; // Move to the next node
    } while(current != head);

    return 0; // Successfully iterated through the list
}

/**
 * free_list - Frees all nodes in a circular linked list
 * @param head: Head of list
 * @return: -1 if list is already empty, 0 if memory was successfully freed
 */
int free_list(Node* head) {
    // TODO: Traverse the list and free each node
    if (is_list_empty(head)) {
        return -1; // List is already empty, no need to free
    }
    Node* current = head; // Start at the head of the list
    Node* new_node = NULL; // Pointer to hold the node to be freed

    do { // Loop through the circular list
        // Store the current node to free it later
        new_node = current; 
        current = current->next; // Move to the next node
        free(new_node); // Free the stored node
    } while (current != head);

    return 0; // Successfully freed the list
}

