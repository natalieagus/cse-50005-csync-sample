/*
 * 02_per_resource_mutex.c
 * =======================
 * Concept: Each resource (account) has its OWN mutex (fine-grained).
 *
 * Threads operating on DIFFERENT accounts proceed in parallel.
 * Threads operating on the SAME account still serialise correctly.
 *
 * Watch the output: operations on acct_A and acct_B interleave freely,
 * but within each account the balance updates are always consistent.
 *
 * Compile:  gcc -pthread 02_per_resource_mutex.c -o 02_per_resource_mutex.out
 * Run:      ./02_per_resource_mutex.out
 */

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

typedef struct {
    pthread_mutex_t lock;
    int balance;
    const char *name;
} account_t;

void deposit(account_t *acct, int amount) {
    pthread_mutex_lock(&acct->lock);
    int before = acct->balance;
    acct->balance += amount;
    printf("[deposit]  %-8s %4d -> %4d  (thread %lu)\n",
           acct->name, before, acct->balance, (unsigned long)pthread_self());
    pthread_mutex_unlock(&acct->lock);
}

void withdraw(account_t *acct, int amount) {
    pthread_mutex_lock(&acct->lock);
    int before = acct->balance;
    acct->balance -= amount;
    printf("[withdraw] %-8s %4d -> %4d  (thread %lu)\n",
           acct->name, before, acct->balance, (unsigned long)pthread_self());
    pthread_mutex_unlock(&acct->lock);
}

typedef struct {
    account_t *acct;
    int is_depositor;
} thread_arg_t;

void *worker(void *arg) {
    thread_arg_t *ta = (thread_arg_t *)arg;
    for (int i = 0; i < 5; i++) {
        if (ta->is_depositor)
            deposit(ta->acct, 100);
        else
            withdraw(ta->acct, 50);
    }
    return NULL;
}

int main(void) {
    printf("=== Per-Resource Mutex ===\n");

    account_t acct_A = { PTHREAD_MUTEX_INITIALIZER, 1000, "acct_A" };
    account_t acct_B = { PTHREAD_MUTEX_INITIALIZER, 2000, "acct_B" };

    printf("Initial: %s=%d, %s=%d\n\n", acct_A.name, acct_A.balance,
           acct_B.name, acct_B.balance);

    thread_arg_t args[4] = {
        { &acct_A, 1 },  /* deposit into A  */
        { &acct_A, 0 },  /* withdraw from A */
        { &acct_B, 1 },  /* deposit into B  */
        { &acct_B, 0 },  /* withdraw from B */
    };

    pthread_t threads[4];
    for (int i = 0; i < 4; i++)
        pthread_create(&threads[i], NULL, worker, &args[i]);
    for (int i = 0; i < 4; i++)
        pthread_join(threads[i], NULL);

    printf("\nFinal: %s=%d (expected 1250), %s=%d (expected 2250)\n",
           acct_A.name, acct_A.balance, acct_B.name, acct_B.balance);

    pthread_mutex_destroy(&acct_A.lock);
    pthread_mutex_destroy(&acct_B.lock);
    return 0;
}
