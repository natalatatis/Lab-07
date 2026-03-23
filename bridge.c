#include "bridge.h"
#include <stdio.h>
#include <time.h>

void bridge_init(Bridge *b){
    b->on_bridge = 0; // No students on the bridge
    b->direction = -1; //No direction yet
    b->waiting[0] = b->waiting[1] = 0; // No students waiting in either direction

    pthread_mutex_init(&b->lock, NULL);
    pthread_cond_init(&b->cond[0], NULL);
    pthread_cond_init(&b->cond[1], NULL);
}

void accessBridge(Bridge *b, int dir, int id, double *wait_time){
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start); // Start waiting time

    pthread_mutex_lock(&b->lock);
    b->waiting[dir]++; // Increment waiting count for the direction
    printf("Inge %02d arrives wanting to go %s\n", id, dir ? "Left" : "Right");

    while(b->on_bridge == MAX_ON_BRIDGE || b->on_bridge > 0 && b->direction != dir){
        pthread_cond_wait(&b->cond[dir], &b->lock); // Wait until it's safe to access the bridge
    }
    b->waiting[dir]--; // Decrement waiting count as the student is now on the bridge
    b->on_bridge++; // Increment the count of students on the bridge
    b->direction = dir; // Set the current direction of the bridge

    clock_gettime(CLOCK_MONOTONIC, &end); // End waiting time
    *wait_time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9; // Calculate wait time in seconds
    printf("Inge %02d crosses to the %s (on bridge: %d)\n",
           id, dir ? "Left" : "Right", b->on_bridge);
    pthread_mutex_unlock(&b->lock);
}

void exitBridge(Bridge *b, int id) {
    pthread_mutex_lock(&b->lock);

    b->on_bridge--;

    printf("Inge %02d exits bridge (on bridge: %d)\n",
           id, b->on_bridge);

    if (b->on_bridge == 0) {
        b->direction = -1;

        if (b->waiting[RIGHT] > 0)
            pthread_cond_broadcast(&b->cond[RIGHT]);
        if (b->waiting[LEFT] > 0)
            pthread_cond_broadcast(&b->cond[LEFT]);
    } else {
        pthread_cond_broadcast(&b->cond[b->direction]);
    }

    pthread_mutex_unlock(&b->lock);
}