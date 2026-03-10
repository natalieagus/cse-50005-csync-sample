/*
 * 06_recursive_mutex.c
 * ====================
 * Concept: A RECURSIVE mutex allows the same thread to lock it
 * multiple times without deadlocking. Each lock increments a hold
 * count; each unlock decrements it. The mutex is truly released
 * only when the count reaches zero.
 *
 * Compare with 05_reentrant_deadlock.c. It has same logic but different mutex type.
 *
 * Compile:  gcc -pthread 06_recursive_mutex.c -o 06_recursive_mutex.out
 * Run:      ./06_recursive_mutex.out
 */

#include <stdio.h>
#include <pthread.h>

pthread_mutex_t mutex;

void init_recursive_mutex(void) {
    pthread_mutexattr_t attr;
    pthread_mutexattr_init(&attr);
    pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);
    pthread_mutex_init(&mutex, &attr);
    pthread_mutexattr_destroy(&attr);
}

void foo(int depth) {
    printf("foo(%d): attempting to lock...\n", depth);
    pthread_mutex_lock(&mutex);    /* hold count incremented */
    printf("foo(%d): locked! (hold count is now %d)\n", depth, 3 - depth);

    if (depth > 0) {
        foo(depth - 1);            /* same thread: no deadlock! */
    }

    pthread_mutex_unlock(&mutex);  /* hold count decremented */
    printf("foo(%d): unlocked. (hold count decremented)\n", depth);
}

int main(void) {
    printf("=== Recursive Mutex (No Deadlock) ===\n\n");

    init_recursive_mutex();

    foo(2);

    printf("\nCompleted successfully! No deadlock.\n");
    printf("The mutex was locked 3 times and unlocked 3 times.\n");

    pthread_mutex_destroy(&mutex);
    return 0;
}
