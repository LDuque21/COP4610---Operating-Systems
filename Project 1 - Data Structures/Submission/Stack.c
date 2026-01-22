#include <stdio.h>
// Stack implementation (LIFO) - Skeleton file
// See a1_header.h for structure and prototype definitions

#include "a1_header.h"

/**
 * init_stack - Initialize a new stack
 * @param stack: Pointer to the stack structure to initialize
 */
void init_stack(Stack* s) {
    s -> top = -1; // top index is initialized as -1
}

// The typeof comment below is a docstring
// They are the documentation commands

/**
 * is_stack_empty - Check if the stack is empty
 * @param stack: Pointer to the stack
 * @return: 1 if stack is empty, 0 otherwise
 */
int is_stack_empty(Stack* stack) {
    if (stack -> top == -1)
        return 1; // Check if the top index is -1, so stack is empty  
    else
        return 0; // Stack is not empty
}

/**
 * is_stack_full - Check if the stack is full
 * @param stack: Pointer to the stack 
 * @return: 1 if stack is full, 0 otherwise
 */
int is_stack_full(Stack* stack) {
    if (stack -> top == MAX_SIZE - 1)
        return 1; // Check if the top index is at max size - 1, in this case 99
    else
        return 0; // Stack is not full
}

/**
 * push - Push an element onto the stack
 * @param stack: Pointer to the stack 
 * @param element: Element to push onto the stack
 * @return: -1 if stack is full, 0 otherwise
 */
int push(Stack* stack, int element) {
    if (stack -> top == MAX_SIZE - 1) {
        return -1; // Stack is full, cannot push
    }
    else {
    stack -> top++; // Increment top index
    stack -> data[stack -> top] = element; // Add element based on the top index
    return 0; // Push successful
    }
}

/**
 * pop - Remove and return the top element from the stack
 * @param stack: Pointer to the stack 
 * @return: Top element if stack is not empty, -1 otherwise
 */
int pop(Stack* stack) {
    if (stack -> top == -1){
        return -1; // Stack is empty, cannot pop
    }
    else {
        int pop = stack -> data[stack -> top]; // Store the top element
        stack -> data[stack -> top] = -1; // Clear the top element
        stack -> top--; // Decrement top index
        return pop; // Return the popped element
    }
}

/**
 * peek_stack - Return the top element without removing it
 * @param stack: Pointer to the stack 
 * @return: Top element if stack is not empty, -1 otherwise
 */
int peek_stack(Stack* stack) {
    if (stack -> top == -1) 
        return -1; // Stack is empty
    else {
        return stack -> data[stack -> top]; // return the top element without removing it
    }
}

/**
 * stack_size - Return the number of elements in the stack
 * @param stack: Pointer to the stack 
 * @return: Number of elements currently in the stack
 */
int stack_size(Stack* stack) {
    if (stack -> top == -1) {
        return 0; // Stack is empty, so 0 elements in stack
    }
    else {
        return stack -> top + 1; // index is always one less than the number of elements
    } 
}

/**
 * list_stack_size - Prints all elements in the stack from top to bottom
 * @param stack Pointer to the Stack 
 * @return: -1 if stack is empty, 0 otherwise after listing elements
 */
int list_stack_elements(Stack* stack) {
   if (stack -> top == -1) {
        return -1; // Stack is empty
   }
   else {
    printf("Stack elements from top to bottom: ");
    for (int i = stack -> top; i >= 0; i--) {
          printf("%d ", stack -> data[i]); // Print elements from top to bottom
          
    }
    printf("\n");
    return 0; // Successfully listed elements
   }

}
