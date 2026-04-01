*This project has been created as part of the 42 curriculum by abdfaddo.*

# Codexion

## Description

Codexion is a multithreaded concurrency project inspired by the classical Dining Philosophers problem.

It simulates multiple coders competing for limited shared resources called dongles. Each coder alternates between compiling, debugging, and refactoring. In order to compile, a coder must acquire two dongles at the same time. If a coder does not start compiling before its deadline, it burns out and the simulation stops.

The purpose of this project is to build a correct and fair synchronization system using POSIX threads, mutexes, condition variables, and custom scheduling logic. The implementation must handle contention, cooldown constraints, precise timing, and safe communication between threads without deadlocks, starvation, or corrupted logs.

---

## Instructions

### Compilation

To compile the project:
make

To rebuild from scratch:
make re

To remove object files:
make clean

To remove object files and the executable:
make fclean

### Execution

Run the program with:
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug time_to_refactor number_of_compiles_required dongle_cooldown scheduler

### Parameters

- number_of_coders: number of coder threads and number of dongles
- time_to_burnout: maximum time in milliseconds a coder can stay without starting a new compile
- time_to_compile: time in milliseconds spent compiling
- time_to_debug: time in milliseconds spent debugging
- time_to_refactor: time in milliseconds spent refactoring
- number_of_compiles_required: number of successful compiles required for each coder before stopping the simulation
- dongle_cooldown: cooldown in milliseconds before a released dongle becomes available again
- scheduler: fifo or edf

### Example

./codexion 3 2000 100 100 100 3 50 fifo

./codexion 5 3000 120 100 100 2 80 edf

---

## Features

- Multithreaded simulation with one thread per coder
- Separate monitor thread for burnout detection
- Serialized logging
- Dongle cooldown handling
- FIFO scheduling
- EDF scheduling
- Custom request queue / heap
- Thread-safe shared state access
- Clean resource allocation and cleanup

---

## Blocking cases handled

Deadlock prevention:
The system prevents circular wait by using a centralized scheduler. Only one eligible coder can attempt resource acquisition at a time.

Coffman conditions:
- Mutual exclusion: respected
- Hold and wait: controlled
- No preemption: respected
- Circular wait: prevented

Starvation prevention:
Fair scheduling is ensured using FIFO or EDF. Coders are served based on order or urgency.

Cooldown handling:
Dongles become available only after cooldown expiration using timestamps.

Precise burnout detection:
A monitor thread checks deadlines and stops the simulation when a coder burns out.

Log serialization:
All logs are protected by a mutex to avoid interleaving.

---

## Thread synchronization mechanisms

pthread_mutex_t:
Used to protect dongles, scheduler, logs, stop flag, and coder state.

pthread_cond_t:
Used for coordination between threads waiting for their turn or resource availability.

Scheduler queue:
Implements FIFO or EDF arbitration using a queue or heap.

Race condition prevention:
All shared data is accessed through synchronized functions and mutexes.

Thread-safe communication:
The monitor sets a stop flag safely and wakes threads using condition variables.

---

## Resources

- POSIX Threads documentation
- Dining Philosophers Problem
- Operating Systems scheduling (EDF)
- Valgrind (Memcheck & Helgrind)

AI usage:
AI was used to understand concurrency concepts, debug synchronization issues, generate tests, and improve documentation. All logic was manually validated.

---

## Testing

- Invalid input tests
- Single coder edge case
- Completion scenarios
- Burnout scenarios
- FIFO and EDF comparison
- Cooldown tests including 0
- Valgrind memory checks
- Helgrind thread checks

---

## Conclusion

Codexion demonstrates a full concurrency system with fair scheduling, precise timing, safe synchronization, and clean resource management.

It ensures no deadlocks, no starvation, and correct behavior under all tested conditions.