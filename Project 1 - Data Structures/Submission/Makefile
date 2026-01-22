# compiler
CC = gcc

# compiler flags
CFLAGS = -Wall -Werror -pedantic 

# Rule 1
A1_Program: driver.o Stack.o Circular_Queue.o Circular_Linked_List.o Min_Heap.o 
	@echo "\nCompiling all object files to create the executable A1_Program"
	$(CC) $(CFLAGS) -o A1_Program driver.o Stack.o Circular_Queue.o Circular_Linked_List.o Min_Heap.o

# Rule 2
driver.o: driver.c a1_header.h
	@echo "\nCompiling driver.c to create driver.o"
	$(CC) $(CFLAGS) -c driver.c

# Rule 3
Stack.o: Stack.c
	@echo "\nCompiling Stack.c to create Stack.o"
	$(CC) $(CFLAGS) -c Stack.c

# Rule 4
Circular_Queue.o: Circular_Queue.c
	@echo "\nCompiling Circular_Queue.c to create Circular_Queue.o"
	$(CC) $(CFLAGS) -c Circular_Queue.c

# Rule 5
Circular_Linked_List.o: Circular_Linked_List.c
	@echo "\nCompiling Circular_Linked_List.c to create Circular_Linked_List.o"
	$(CC) $(CFLAGS) -c Circular_Linked_List.c

# Rule 6
Min_Heap.o: Min_Heap.c
	@echo "\nCompiling Min_Heap.c to create Min_Heap.o"
	$(CC) $(CFLAGS) -c Min_Heap.c

# Rule 7
clean:
	@echo "\nCleaning up object files and executable"
	rm -f *.o A1_Program
	@echo "\nCleanup complete"