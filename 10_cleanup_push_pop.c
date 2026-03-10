/*
 * 10_cleanup_push_pop.c
 * =====================
 * Concept: pthread_cleanup_push / pthread_cleanup_pop register a
 * cleanup handler that runs when the thread is cancelled or when
 * the cleanup scope exits (if you pass 1 to pop).
 *
 * This is the POSIX equivalent of try-finally for lock release.
 *
 * The demo creates a thread, lets it acquire a lock and register
 * a cleanup handler, then cancels the thread. The cleanup handler
 * ensures the lock is released despite the cancellation.
 *
 * Compile:  gcc -pthread 10_cleanup_push_pop.c -o 10_cleanup_push_pop.out
 * Run:      ./10_cleanup_push_pop.out
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
int shared_value = 0;

void cleanup_unlock(void *arg) {
    printf("  [cleanup handler] Unlocking mutex (thread was cancelled or scope ended).\n");
    pthread_mutex_unlock((pthread_mutex_t *)arg);
}

/* --- Demo 1: Normal exit with cleanup_pop(1) --- */
void *normal_worker(void *arg) {
    (void)arg;
    printf("[normal worker] Acquiring lock...\n");
    pthread_mutex_lock(&mutex);

    /* Register cleanup handler */
    pthread_cleanup_push(cleanup_unlock, &mutex);

    shared_value += 10;
    printf("[normal worker] shared_value = %d\n", shared_value);

    /* pop(1) means: execute the handler (unlock the mutex) */
    pthread_cleanup_pop(1);

    printf("[normal worker] After cleanup_pop, lock is released.\n");
    return NULL;
}

/* --- Demo 2: Thread cancellation with cleanup handler --- */
void *cancellable_worker(void *arg) {
    (void)arg;
    printf("[cancellable worker] Acquiring lock...\n");
    pthread_mutex_lock(&mutex);

    pthread_cleanup_push(cleanup_unlock, &mutex);

    shared_value += 20;
    printf("[cancellable worker] shared_value = %d\n", shared_value);
    printf("[cancellable worker] Now sleeping (cancellation point)...\n");

    /* sleep() is a cancellation point: if another thread calls
     * pthread_cancel on us, we will be cancelled HERE, and the
     * cleanup handler will run automatically. */
    sleep(5);

    /* We should not reach here if cancelled */
    printf("[cancellable worker] Woke up (NOT cancelled).\n");

    pthread_cleanup_pop(1);
    return NULL;
}

int main(void) {
    pthread_t t;

    printf("=== pthread_cleanup_push / pthread_cleanup_pop ===\n\n");

    /* --- Demo 1: Normal flow --- */
    printf("--- Demo 1: Normal exit ---\n");
    pthread_create(&t, NULL, normal_worker, NULL);
    pthread_join(t, NULL);
    printf("shared_value = %d\n\n", shared_value);

    /* --- Demo 2: Cancellation --- */
    printf("--- Demo 2: Thread cancellation ---\n");
    pthread_create(&t, NULL, cancellable_worker, NULL);

    /* Give the worker time to acquire the lock and start sleeping */
    usleep(200000);  /* 200 ms */

    printf("[main] Cancelling the worker thread...\n");
    pthread_cancel(t);
    pthread_join(t, NULL);
    printf("[main] Worker thread joined.\n");

    /* Verify we can still acquire the lock (it was cleaned up properly) */
    printf("[main] Trying to acquire lock to verify it was released...\n");
    pthread_mutex_lock(&mutex);
    printf("[main] Lock acquired! Cleanup handler worked correctly.\n");
    printf("[main] shared_value = %d\n", shared_value);
    pthread_mutex_unlock(&mutex);

    printf("\n=== All demos completed. No lock leaks! ===\n");

    pthread_mutex_destroy(&mutex);
    return 0;
}
