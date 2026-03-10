/*
 * 01_single_shared_mutex.c
 * ========================
 * Concept: A single mutex protects ALL shared state (coarse-grained).
 *
 * Both deposit() and withdraw() share one lock, so at most one thread
 * can be inside either function at any time even if they operate on
 * conceptually independent data.
 *
 * Compile:  gcc -pthread 01_single_shared_mutex.c -o 01_single_shared_mutex.out
 * Run:      ./01_single_shared_mutex.out
 */

#include <stdio.h>
#include <pthread.h>

/* ---------- shared state ---------- */
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
int balance = 1000;

/* ---------- operations ---------- */
void deposit(int amount) {
    pthread_mutex_lock(&mutex);
    int before = balance;
    balance += amount;
    printf("[deposit]  %d -> %d  (thread %lu)\n",
           before, balance, (unsigned long)pthread_self());
    pthread_mutex_unlock(&mutex);
}

void withdraw(int amount) {
    pthread_mutex_lock(&mutex);
    int before = balance;
    balance -= amount;
    printf("[withdraw] %d -> %d  (thread %lu)\n",
           before, balance, (unsigned long)pthread_self());
    pthread_mutex_unlock(&mutex);
}

/* ---------- thread routines ---------- */
void *depositor(void *arg) {
    (void)arg;
    for (int i = 0; i < 5; i++) deposit(100);
    return NULL;
}

void *withdrawer(void *arg) {
    (void)arg;
    for (int i = 0; i < 5; i++) withdraw(50);
    return NULL;
}

/* ---------- main ---------- */
int main(void) {
    printf("=== Single Shared Mutex ===\n");
    printf("Initial balance: %d\n\n", balance);

    pthread_t t1, t2;
    pthread_create(&t1, NULL, depositor, NULL);
    pthread_create(&t2, NULL, withdrawer, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("\nFinal balance: %d  (expected: 1000 + 5*100 - 5*50 = 1250)\n", balance);

    pthread_mutex_destroy(&mutex);
    return 0;
}
