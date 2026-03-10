# Synchronization in C (POSIX Threads) -- Companion Code

Each file is a standalone, self-contained C program that demonstrates one
synchronization concept from the course notes. Compile any file with:

```
gcc -pthread <filename>.c -o <filename>.out
./<filename>.out
```

## File Listing

| #   | File                           | Concept                                              | Safe to run?       |
| --- | ------------------------------ | ---------------------------------------------------- | ------------------ |
| 01  | `01_single_shared_mutex.c`     | One mutex protects all shared state (coarse-grained) | Yes                |
| 02  | `02_per_resource_mutex.c`      | Each resource has its own mutex (fine-grained)       | Yes                |
| 03  | `03_static_lock.c`             | File-scope (class-level) lock vs per-instance lock   | Yes                |
| 04  | `04_condition_broadcast.c`     | Turn-based scheduling with broadcast wakeup          | Yes                |
| 05  | `05_reentrant_deadlock.c`      | Default mutex deadlocks on re-lock from same thread  | **HANGS** (Ctrl+C) |
| 06  | `06_recursive_mutex.c`         | Recursive mutex allows re-lock from same thread      | Yes                |
| 07  | `07_fine_grained_conditions.c` | One condvar per thread for precise signalling        | Yes                |
| 08  | `08_lock_leak.c`               | Early return leaks the lock, blocking later threads  | **HANGS** (Ctrl+C) |
| 09  | `09_cleanup_patterns.c`        | `goto cleanup` and minimal-lock-region patterns      | Yes                |
| 10  | `10_cleanup_push_pop.c`        | `pthread_cleanup_push/pop` for cancellation safety   | Yes                |

## Suggested Order

Work through them in order. Files 05 and 08 are **intentionally buggy** and
will hang forever, this is the point! Run them, observe the hang, then
compare with their "fixed" counterparts (06 and 09 respectively).

## Experiment Ideas

- **04**: Change `#define USE_BROADCAST 1` to `0` and recompile. The program
  will likely deadlock. Why?
- **05 vs 06**: Same recursive function, different mutex type. Compare output.
- **08 vs 09**: Same logic, but 09 uses proper cleanup. Compare behaviour
  under the simulated failure.
