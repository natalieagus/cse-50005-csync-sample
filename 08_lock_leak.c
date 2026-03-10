/*
 * 08_lock_leak.c
 * ==============
 * Concept: An early return inside a locked region causes a LOCK LEAK.
 * The mutex is never unlocked, and the next thread that tries to
 * acquire it will block forever (deadlock).
 *
 * We simulate a malloc failure to trigger the early return.
 *
 * Expected: Thread 1 "fails" and returns without unlocking.
 *           Thread 2 hangs trying to acquire the same lock.
 *           Program never finishes (Ctrl+C to kill).
 *
 * Compile:  gcc -pthread 08_lock_leak.c -o 08_lock_leak.out
 * Run:      ./08_lock_leak.out
 *           (then Ctrl+C after observing the hang)
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
int shared_value = 0;

/* Simulates a function that "fails" and leaks the lock */
void dangerous_function(int thread_id, int should_fail) {
    printf("[Thread %d] Acquiring lock...\n", thread_id);
    pthread_mutex_lock(&mutex);
    printf("[Thread %d] Lock acquired.\n", thread_id);

    if (should_fail) {
        printf("[Thread %d] ERROR: simulated failure! Returning early...\n", thread_id);
        printf("[Thread %d] BUG: forgot to unlock! Lock is leaked!\n", thread_id);
        return;  /* *** BUG: mutex is never unlocked! *** */
    }

    shared_value += 10;
    printf("[Thread %d] Updated shared_value to %d\n", thread_id, shared_value);
    pthread_mutex_unlock(&mutex);
    printf("[Thread %d] Lock released.\n", thread_id);
}

void *worker(void *arg) {
    int id = *(int *)arg;
    /* Thread 0 will "fail", thread 1 will try normally */
    dangerous_function(id, (id == 0) ? 1 : 0);
    return NULL;
}

int main(void) {
    setbuf(stdout, NULL);  /* unbuffered so output appears before hang */
    printf("=== Lock Leak Demonstration ===\n");
    printf("Thread 0 will leak the lock. Thread 1 will hang forever.\n");
    printf("Press Ctrl+C to kill after observing the hang.\n\n");

    pthread_t t0, t1;
    int id0 = 0, id1 = 1;

    pthread_create(&t0, NULL, worker, &id0);
    pthread_join(t0, NULL);  /* wait for thread 0 to finish (with the leak) */

    printf("\n--- Thread 0 is done, but the lock is still held! ---\n\n");

    pthread_create(&t1, NULL, worker, &id1);
    pthread_join(t1, NULL);  /* thread 1 will hang here forever */

    /* Never reached */
    printf("Both threads completed (you should NOT see this).\n");

    pthread_mutex_destroy(&mutex);
    return 0;
}
