#ifndef BRIDGE_H
#define BRIDGE_H

#include <pthread.h>

// Bridge can hold at most 4 students
#define MAX_ON_BRIDGE 4

// Directions
#define RIGHT 0
#define LEFT 1

typedef struct{
    int on_bridge; // Number of students currently on the bridge
    int direction; // Current direction of the bridge 
    int waiting[2]; // How many students are waiting to go right or left

    pthread_mutex_t lock; 
    pthread_cond_t cond[2];
} Bridge;

void bridge_init(Bridge *bridge);
void accessBridge(Bridge *bridge, int dir, int id, double *wait_time);
void exitBridge(Bridge *bridge, int id);

#endif