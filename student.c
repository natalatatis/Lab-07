#include "student.h"
#include <stdlib.h>
#include <unistd.h>

// Student's id and the bridge where they will go
typedef struct{
    int id;
    Bridge *bridge;
} StudentArgs;


// Student
void *student(void *arg){
    StudentArgs *args = (StudentArgs *)arg;
    int id = args->id;
    Bridge *bridge = args->bridge;

    // Random 0 for right, 1 for left
    int dir = rand() % 2;

    double wait_time;
    accessBridge(bridge, dir, id, &wait_time); // Access the bridge

    // Simulate crossing the bridge
    usleep((rand() % 1000 + 500) * 1000); // Sleep for 0.5 to 1.5 seconds

    exitBridge(bridge, id); // Exit the bridge

    free(args); // Free the allocated memory for arguments
    return NULL;
}