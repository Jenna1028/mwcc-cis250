#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <semaphore.h>
 
#define ORDER_QUANTITY 30

//Store inventory and semaphore in a shared structure
struct SharedData {
	int inventory;
	sem_t semaphore;
};
 
int main(void)
{
    // Allocate shared memory for inventory and semaphore
    struct SharedData *shared = mmap(
        NULL,
        sizeof(struct SharedData),
        PROT_READ | PROT_WRITE,
        MAP_SHARED | MAP_ANONYMOUS,
        -1,
        0
    );
 
    if (shared == MAP_FAILED) {
        perror("mmap");
        return 1;
    }
 
    shared->inventory = 100;
    
    //allow only one process to access inventory at a tie
    if (sem_init(&shared->semaphore, 1, 1) == -1){
	perror("sem_init");
	munmap(shared, sizeof(struct SharedData));
	return 1;
    }
 
    printf("Starting inventory: %d\n", shared->inventory);
    fflush(stdout);
 
    // Create first order-processing process
    pid_t pid1 = fork();
 
    if (pid1 < 0) {
        perror("fork");
        
	//Destroy semaphore and realese shared memory
	sem_destroy(&shared->semaphore);
	munmap(shared, sizeof(struct SharedData));
        return 1;
    }
 
    if (pid1 == 0) {
    	// Lock the semaphore before accessing shared inventory
    	if (sem_wait(&shared->semaphore) == -1) {
        	perror("sem_wait");
        	_exit(1);
    	}

    	// Process customer order 1
    	int available = shared->inventory;

    	if (available >= ORDER_QUANTITY) {
        	available -= ORDER_QUANTITY;
        	shared->inventory = available;

        	printf("Order 1 fulfilled: %d units\n",
               	        ORDER_QUANTITY);
    	}

    	// release the semaphore so another process can access inventory
    	sem_post(&shared->semaphore);

    	fflush(stdout);
    	_exit(0);
     }
 
     // Create second order processing process
     pid_t pid2 = fork();
 
     if (pid2 < 0) {
    	 perror("fork");
    	 waitpid(pid1, NULL, 0);

    	 // destroy semaphore and release shared memory
    	 sem_destroy(&shared->semaphore);
    	 munmap(shared, sizeof(struct SharedData));
    	 return 1;
     }

     if (pid2 == 0) {
     // Lock the semaphore before accessing shared inventory
     if (sem_wait(&shared->semaphore) == -1) {
         perror("sem_wait");
         _exit(1);
     }

     // Process customer order 2
     int available = shared->inventory;

     if (available >= ORDER_QUANTITY) {
         available -= ORDER_QUANTITY;
         shared->inventory = available;

         printf("Order 2 fulfilled: %d units\n",
               	 ORDER_QUANTITY);
     }

    	// Release the semaphore so another process can access inventory
    	sem_post(&shared->semaphore);

    	fflush(stdout);
    	_exit(0);
     }
 
     // Wait for both order-processing processes
     waitpid(pid1, NULL, 0);
     waitpid(pid2, NULL, 0);
 
     printf("\nExpected inventory: 40\n");
     printf("Actual inventory:   %d\n", shared->inventory);
 
     //Destory the semaphore
     sem_destroy(&shared->semaphore);

     // Release shared memory
     munmap(shared, sizeof(struct SharedData));
 
     return 0;
}
