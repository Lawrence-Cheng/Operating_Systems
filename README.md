# Operating Systems

Six C programs on process creation, interprocess communication, multithreading, and synchronization, written with the POSIX API. They are the programming assignments of the Operating Systems course (Spring 2026) at National Taiwan University, based on exercises from *Operating System Concepts* (Silberschatz, Galvin, and Gagne).

| Program | Topic | Key calls |
|---|---|---|
| [`process/collatz.c`](process/collatz.c) | Process creation | `fork`, `wait` |
| [`process/collatz_shm.c`](process/collatz_shm.c) | Shared memory | `shm_open`, `ftruncate`, `mmap`, `shm_unlink` |
| [`process/filecopy.c`](process/filecopy.c) | Pipes | `pipe`, `fork`, `read`, `write` |
| [`threads/mtsort.c`](threads/mtsort.c) | Multithreading | `pthread_create`, `pthread_join` |
| [`threads/pi_mc.c`](threads/pi_mc.c) | Multithreading | `pthread_create`, `pthread_join` |
| [`sync/pi_ml.c`](sync/pi_ml.c) | Mutual exclusion | `pthread_mutex_lock`, `pthread_mutex_unlock`, `rand_r` |

[`sync/critical_section_proof.pdf`](sync/critical_section_proof.pdf) is a written proof that Eisenberg and McGuire's n-process algorithm satisfies mutual exclusion, progress, and bounded waiting.

## Build

```bash
make          # builds all six programs into bin/
make clean
```

The programs build without warnings under `-Wall -Wextra` and were tested on macOS (Apple clang, arm64).

## Processes and interprocess communication

### `collatz`: process creation

The parent forks a child, and the child prints the Collatz sequence of the given number. The parent waits for the child before it exits. The argument is validated with `strtol`, so non-numeric, fractional, and non-positive inputs are rejected.

```
$ ./bin/collatz 35
Child process (PID: 94271) generating Collatz sequence for 35:
35, 106, 53, 160, 80, 40, 20, 10, 5, 16, 8, 4, 2, 1
Child process finished.
Parent process (PID: 94269) waiting for child process (PID: 94271) to complete.
Parent process has been notified that child process finished. Exiting.
```

### `collatz_shm`: shared memory

The same problem, but the child writes the sequence into a POSIX shared-memory object and the parent reads it after the child finishes. The parent creates and maps the object before `fork`, so both processes share the mapping. Writes are bounded by the size of the region, and the object is unlinked at the end.

```
$ ./bin/collatz_shm 8
Child process (PID: 94273) generating Collatz sequence for 8:
8, 4, 2, 1
Child process (PID: 94273) finished writing to shared memory.
Parent process (PID: 94272) waiting for child to finish...
Parent reading from Shared Memory:
8, 4, 2, 1
```

### `filecopy`: pipes

Copies a file through an ordinary pipe. The parent reads the input file and writes it into the pipe, and the child reads from the pipe and writes the output file. Each process closes the pipe end it does not use, and closing the write end signals end-of-file to the child.

The parent writes while the child reads, so files larger than the pipe buffer are handled. A 5 MB binary file was copied and compared byte for byte with `cmp`.

```
$ ./bin/filecopy process/input.txt output.txt
$ cmp process/input.txt output.txt && echo identical
identical
```

## Threads

### `mtsort`: multithreaded sorting

Two sorting threads each sort one half of the array in place, and a third thread merges the two sorted halves into a second array. Each thread receives its index range through a struct passed to `pthread_create`.

```
$ ./bin/mtsort 7 12 19 3 18 4 2 6 15 8
Original array: 7 12 19 3 18 4 2 6 15 8
Parent thread: creating sorting threads...
Sorting thread 0: sorting sublist [7, 12, 19, 3, 18]
Sorting thread 0: finished.
Parent thread: waiting for sorting threads to finish...
Sorting thread 1: sorting sublist [4, 2, 6, 15, 8]
Sorting thread 1: finished.

Parent thread: creating merging thread...
Merging thread: merging two sorted sublists...
Merging thread: finished.

Parent thread: all threads have finished.
Sorted array: 2 3 4 6 7 8 12 15 18 19
```

### `pi_mc`: Monte Carlo estimate of π

A worker thread generates random points in the square [-1, 1] × [-1, 1] and counts those that fall inside the unit circle. The main thread joins the worker and computes π ≈ 4 × (points in circle) / (total points).

```
$ ./bin/pi_mc 1000000
Main thread: worker thread has finished.
Total points = 1000000
Points in circle = 785710
Estimated PI = 3.142840
```

## Synchronization

### `pi_ml`: mutex locks

Five threads each generate 1,000 points. Each thread counts its hits in a local variable and takes the mutex once, at the end, to add its totals to the shared counters. This keeps the critical section short and avoids locking on every point.

Each thread uses `rand_r` with its own seed, because `rand` keeps shared hidden state and is not safe to call from several threads.

```
$ ./bin/pi_ml
Thread ID 0x16f863000 generated points : 1000
Thread ID 0x16f863000 points in circle : 782
Thread ID 0x16fa93000 generated points : 1000
Thread ID 0x16fa93000 points in circle : 794
Thread ID 0x16f97b000 generated points : 1000
Thread ID 0x16f97b000 points in circle : 772
Thread ID 0x16f8ef000 generated points : 1000
Thread ID 0x16f8ef000 points in circle : 817
Thread ID 0x16fa07000 generated points : 1000
Thread ID 0x16fa07000 points in circle : 794
Main thread: worker threads have finished.
Total generated points : 5000
Total points in circle : 3959
Estimated PI           : 3.167200
```

### Critical-section proof

The PDF examines an n-process solution to the critical-section problem that uses a `flag` array with three states (`idle`, `want_in`, `in_cs`) and a shared `turn` variable. It argues each of the three requirements in turn:

- **Mutual exclusion**: a process enters only after it scans every other process and finds none in `in_cs`.
- **Progress**: only processes that are not `idle` take part in the decision, and the first such process after `turn` in circular order can always proceed.
- **Bounded waiting**: `turn` advances in circular order to the next non-idle process, so a waiting process is reached after a bounded number of other entries.

## Repository layout

```
.
├── Makefile
├── process/     fork, shared memory, pipes
├── threads/     Pthreads
└── sync/        mutex locks, critical-section proof
```
