/*
 * 09_cleanup_patterns.c
 * =====================
 * Concept: Two idiomatic C patterns for avoiding lock leaks.
 *
 * Pattern 1: "goto cleanup", all exit paths converge on a single
 *            cleanup label that always unlocks the mutex.
 *
 * Pattern 2: "Minimise the locked region", do fallible work
 *            (malloc, I/O) OUTSIDE the lock, so early returns
 *            cannot leak the lock.
 *
 * Both patterns are demonstrated and both succeed without leaking.
 *
 * Compile:  gcc -pthread 09_cleanup_patterns.c -o 09_cleanup_patterns.out
 * Run:      ./09_cleanup_patterns.out
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
int shared_value = 0;

/* ============================================================
 * Pattern 1: goto cleanup
 * All error paths jump to "cleanup:", which always unlocks.
 * ============================================================ */
void goto_cleanup_demo(int simulate_failure) {
    int *data = NULL;
    int result = -1;

    printf("[goto cleanup] Acquiring lock...\n");
    pthread_mutex_lock(&mutex);

    data = malloc(1024 * sizeof(int));
    if (data == NULL || simulate_failure) {
        printf("[goto cleanup] Allocation failed (or simulated)! "
               "Jumping to cleanup...\n");
        goto cleanup;
    }

    /* Normal work */
    data[0] = 42;
    shared_value += data[0];
    result = 0;
    printf("[goto cleanup] Work done. shared_value = %d\n", shared_value);

cleanup:
    free(data);  /* free(NULL) is safe in C */
    pthread_mutex_unlock(&mutex);
    printf("[goto cleanup] Lock released safely (result=%d).\n\n", result);
}

/* ============================================================
 * Pattern 2: Minimise the locked region
 * Do allocation BEFORE locking. If it fails, no lock is held.
 * ============================================================ */
void minimal_lock_demo(int simulate_failure) {
    /* Fallible work happens OUTSIDE the lock */
    printf("[minimal lock] Allocating memory (no lock held)...\n");
    int *data = malloc(1024 * sizeof(int));
    if (data == NULL || simulate_failure) {
        printf("[minimal lock] Allocation failed (or simulated)! "
               "Returning safely (no lock held).\n\n");
        free(data);
        return;  /* safe: no lock is held */
    }

    data[0] = 99;

    /* Only the shared-state update is inside the lock */
    printf("[minimal lock] Acquiring lock (only for shared state update)...\n");
    pthread_mutex_lock(&mutex);
    shared_value += data[0];
    printf("[minimal lock] shared_value = %d\n", shared_value);
    pthread_mutex_unlock(&mutex);
    printf("[minimal lock] Lock released.\n");

    free(data);
    printf("[minimal lock] Done.\n\n");
}

int main(void) {
    printf("=== Cleanup Patterns ===\n\n");

    printf("--- Pattern 1: goto cleanup (success case) ---\n");
    goto_cleanup_demo(0);

    printf("--- Pattern 1: goto cleanup (failure case) ---\n");
    goto_cleanup_demo(1);

    printf("--- Pattern 2: minimal lock region (success case) ---\n");
    minimal_lock_demo(0);

    printf("--- Pattern 2: minimal lock region (failure case) ---\n");
    minimal_lock_demo(1);

    printf("=== All patterns completed without lock leaks! ===\n");
    printf("Final shared_value = %d\n", shared_value);

    pthread_mutex_destroy(&mutex);
    return 0;
}
