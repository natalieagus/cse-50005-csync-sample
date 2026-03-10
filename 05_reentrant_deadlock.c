/*
 * 05_reentrant_deadlock.c
 * =======================
 * Concept: A default (non-recursive) mutex DEADLOCKS when the same
 * thread tries to lock it a second time.
 *
 * foo() acquires the mutex, then calls itself recursively.
 * The recursive call tries to lock the SAME mutex -> deadlock.
 *
 * Expected output: prints "Locked at depth 2" and then HANGS forever.
 * You will need to kill the program with Ctrl+C.
 *
 * Compile:  gcc -pthread 05_reentrant_deadlock.c -o 05_reentrant_deadlock.out
 * Run:      ./05_reentrant_deadlock.out
 *           (then Ctrl+C to kill it after observing the hang)
 */

#include <stdio.h>
#include <pthread.h>

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void foo(int depth) {
    printf("foo(%d): attempting to lock...\n", depth);
    pthread_mutex_lock(&mutex);
    printf("foo(%d): locked successfully!\n", depth);

    if (depth > 0) {
        foo(depth - 1);  /* DEADLOCK here: same thread, same lock */
    }

    pthread_mutex_unlock(&mutex);
    printf("foo(%d): unlocked.\n", depth);
}

int main(void) {
    setbuf(stdout, NULL);  /* unbuffered so output appears before deadlock */
    printf("=== Reentrance Lockout (Deadlock Demo) ===\n");
    printf("This program will HANG after locking at depth 2.\n");
    printf("Press Ctrl+C to kill it.\n\n");

    foo(2);

    /* We never reach here due to deadlock */
    printf("Completed (you should NOT see this line).\n");

    pthread_mutex_destroy(&mutex);
    return 0;
}
