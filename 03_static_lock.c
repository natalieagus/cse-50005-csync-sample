/*
 * 03_static_lock.c
 * ================
 * Concept: A file-scope (static) mutex acts as a "class-level" lock,
 * independent of any per-instance lock.
 *
 * Here, a global counter is protected by a static mutex, while each
 * worker also has its own per-instance counter with its own lock.
 * Both locks coexist without interfering.
 *
 * Compile:  gcc -pthread 03_static_lock.c -o 03_static_lock.out
 * Run:      ./03_static_lock.out
 */

#include <stdio.h>
#include <pthread.h>

/* --- "class-level" lock: one lock shared across ALL instances --- */
static pthread_mutex_t class_lock = PTHREAD_MUTEX_INITIALIZER;
static int global_counter = 0;

/* --- per-instance data with its own lock --- */
typedef struct {
    pthread_mutex_t lock;
    int local_counter;
    int id;
} instance_t;

void increment_global(void) {
    pthread_mutex_lock(&class_lock);
    global_counter++;
    printf("  [class lock]    global_counter = %d  (thread %d-ish)\n",
           global_counter, global_counter);  /* rough, for illustration */
    pthread_mutex_unlock(&class_lock);
}

void increment_local(instance_t *inst) {
    pthread_mutex_lock(&inst->lock);
    inst->local_counter++;
    printf("  [instance lock] instance %d: local_counter = %d\n",
           inst->id, inst->local_counter);
    pthread_mutex_unlock(&inst->lock);
}

void *worker(void *arg) {
    instance_t *inst = (instance_t *)arg;
    for (int i = 0; i < 3; i++) {
        increment_local(inst);   /* per-instance lock */
        increment_global();      /* class-level lock  */
    }
    return NULL;
}

int main(void) {
    printf("=== Static (Class-Level) Lock ===\n\n");

    instance_t instances[3];
    pthread_t threads[3];

    for (int i = 0; i < 3; i++) {
        instances[i].lock = (pthread_mutex_t)PTHREAD_MUTEX_INITIALIZER;
        instances[i].local_counter = 0;
        instances[i].id = i;
        pthread_create(&threads[i], NULL, worker, &instances[i]);
    }
    for (int i = 0; i < 3; i++)
        pthread_join(threads[i], NULL);

    printf("\n--- Results ---\n");
    printf("global_counter = %d (expected 9: 3 threads x 3 increments)\n",
           global_counter);
    for (int i = 0; i < 3; i++) {
        printf("instance %d: local_counter = %d (expected 3)\n",
               i, instances[i].local_counter);
        pthread_mutex_destroy(&instances[i].lock);
    }

    pthread_mutex_destroy(&class_lock);
    return 0;
}
