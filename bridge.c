#include "bridge.h"
#include <stdio.h>
#include <time.h>

// Initialize the bridge
void bridge_init(Bridge *b){
    b->on_bridge = 0; // No students on the bridge
    b->direction = -1; //No direction yet
    b->waiting[0] = b->waiting[1] = 0; // No students waiting in either direction

    pthread_mutex_init(&b->lock, NULL); // Initialize mutex
    pthread_cond_init(&b->cond[0], NULL); // Initialize condition variable for right
    pthread_cond_init(&b->cond[1], NULL);  // Initialize condition variable for left
}



// This function is called when a student tries to enter the bridge
void accessBridge(Bridge *b, int dir, int id, double *wait_time){
    struct timespec start, end; // Calculate waiting time

    clock_gettime(CLOCK_MONOTONIC, &start); // Start waiting time

    pthread_mutex_lock(&b->lock); // Lock the bridge before cheking or modifying shared values

    b->waiting[dir]++; // Increment waiting count for the direction

    printf("Inge %02d arrives wanting to go %s\n", id, dir ? "Left" : "Right");

    // Check whether the bridge is full or if the person waiting wants to go on the opposite direction of those on the bridge
    while(b->on_bridge == MAX_ON_BRIDGE || (b->on_bridge > 0 && b->direction != dir)){
        pthread_cond_wait(&b->cond[dir], &b->lock); // Wait until it's safe to access the bridge
    }

    b->waiting[dir]--; // Decrement waiting count as the student is now on the bridge
    b->on_bridge++; // Increment the count of students on the bridge
    b->direction = dir; // Set the current direction of the bridge

    clock_gettime(CLOCK_MONOTONIC, &end); // End waiting time
    *wait_time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9; // Calculate wait time in seconds

    printf("Inge %02d crosses to the %s (on bridge: %d)\n",
           id, dir ? "Left" : "Right", b->on_bridge);
    pthread_mutex_unlock(&b->lock); // Release lock
}

void exitBridge(Bridge *b, int id) {
    pthread_mutex_lock(&b->lock); // Lock shared state

    b->on_bridge--; // Decrement number of students on the bridge

    printf("Inge %02d exits bridge (on bridge: %d)\n",
           id, b->on_bridge);

    
    if (b->on_bridge == 0) {
        // If bridge is empty, no current direction
        b->direction = -1;

        // Wake up all thereads
        if (b->waiting[RIGHT] > 0)
            pthread_cond_broadcast(&b->cond[RIGHT]);
        if (b->waiting[LEFT] > 0)
            pthread_cond_broadcast(&b->cond[LEFT]);
    } else {
        /* Wake up the threads waiting in the same direction of the ones
         currently on the bridge*/
        pthread_cond_broadcast(&b->cond[b->direction]);
    }

    pthread_mutex_unlock(&b->lock); // Release lock
}