/*
 * 04_condition_broadcast.c
 * ========================
 * Concept: N threads take turns using a shared "turn" variable.
 * Only the thread whose id == turn may proceed.
 *
 * Uses pthread_cond_broadcast to wake ALL waiting threads.
 * Each woken thread re-checks (while loop) whether it is really its turn.
 *
 * Try changing BROADCAST to 0 to use signal instead of broadcast.
 * With signal, the program will likely DEADLOCK because the wrong
 * thread may be woken and the correct thread stays asleep.
 *
 * Compile:  gcc -pthread 04_condition_broadcast.c -o 04_condition_broadcast.out
 * Run:      ./04_condition_broadcast.out
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define N       5
#define ROUNDS  3

/* Toggle this to 0 to see what happens with signal instead of broadcast */
#define USE_BROADCAST 1

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t  cond  = PTHREAD_COND_INITIALIZER;
int turn = 0;

void *do_work(void *arg) {
    int id = *(int *)arg;

    for (int r = 0; r < ROUNDS; r++) {
        pthread_mutex_lock(&mutex);

        while (turn != id) {
            printf("  Thread %d: not my turn (turn=%d), sleeping...\n", id, turn);
            pthread_cond_wait(&cond, &mutex);
            printf("  Thread %d: woke up, checking... (turn=%d)\n", id, turn);
        }

        /* === CRITICAL SECTION === */
        printf(">> Thread %d: round %d  [my turn!]\n", id, r);
        turn = (turn + 1) % N;

#if USE_BROADCAST
        pthread_cond_broadcast(&cond);  /* wake ALL */
#else
        pthread_cond_signal(&cond);     /* wake ONE (may deadlock!) */
#endif
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int main(void) {
    printf("=== Condition Synchronisation (broadcast=%d) ===\n\n", USE_BROADCAST);

    pthread_t threads[N];
    int ids[N];

    for (int i = 0; i < N; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, do_work, &ids[i]);
    }
    for (int i = 0; i < N; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("\nAll threads completed successfully.\n");

    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);
    return 0;
}
