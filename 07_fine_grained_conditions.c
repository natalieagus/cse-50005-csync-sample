/*
 * 07_fine_grained_conditions.c
 * ============================
 * Concept: One condition variable PER THREAD, all sharing a single mutex.
 * This lets us use pthread_cond_signal (wake ONE) instead of broadcast
 * (wake ALL), because we know exactly which thread to wake.
 *
 * Compare with 04_condition_broadcast.c: same turn-based logic, but
 * much more efficient wakeup. Only the next thread is signalled.
 *
 * Compile:  gcc -pthread 07_fine_grained_conditions.c -o 07_fine_grained_conditions.out
 * Run:      ./07_fine_grained_conditions.out
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define N       5
#define ROUNDS  3

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t  cond_vars[N];  /* one condition per thread */
int turn = 0;

void *do_work(void *arg) {
    int id = *(int *)arg;

    for (int r = 0; r < ROUNDS; r++) {
        pthread_mutex_lock(&mutex);

        while (turn != id) {
            printf("  Thread %d: not my turn (turn=%d), waiting on cond_vars[%d]\n",
                   id, turn, id);
            pthread_cond_wait(&cond_vars[id], &mutex);
        }

        /* === CRITICAL SECTION === */
        printf(">> Thread %d: round %d  [my turn!]\n", id, r);
        turn = (turn + 1) % N;

        /* Signal ONLY the next thread's condition variable */
        printf("   Thread %d: signalling cond_vars[%d] (next thread)\n", id, turn);
        pthread_cond_signal(&cond_vars[turn]);
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int main(void) {
    printf("=== Fine-Grained Condition Variables ===\n");
    printf("Each thread waits on its own condvar; only the next thread is woken.\n\n");

    pthread_t threads[N];
    int ids[N];

    for (int i = 0; i < N; i++) {
        pthread_cond_init(&cond_vars[i], NULL);
        ids[i] = i;
        pthread_create(&threads[i], NULL, do_work, &ids[i]);
    }
    for (int i = 0; i < N; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("\nAll threads completed successfully.\n");

    pthread_mutex_destroy(&mutex);
    for (int i = 0; i < N; i++)
        pthread_cond_destroy(&cond_vars[i]);

    return 0;
}
