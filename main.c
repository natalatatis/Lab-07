#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#include "bridge.h"
#include "student.h"

typedef struct {
    int id;
    Bridge *bridge;
} StudentArgs;


int main() {
    srand(time(NULL));

    // Create Bridge struct and initialize it
    Bridge bridge;
    bridge_init(&bridge);

    // Create 10 threads
    int n = 10;
    pthread_t threads[n];

    for (int i = 0; i < n; i++) {
        StudentArgs *args = malloc(sizeof(StudentArgs));
        args->id = i + 1; // id of the student
        args->bridge = &bridge; // bridge

        pthread_create(&threads[i], NULL, student, args); // Create thread
    }

    double total_wait = 0;

    for (int i = 0; i < n; i++) {
        void *ret;
        pthread_join(threads[i], &ret);
        total_wait += (long)ret / 1000.0;
    }

    // Waiting time
    printf("\nAverage waiting time: %.2f seconds\n", total_wait / n);

    return 0;
}