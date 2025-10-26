# Assignment 3: Thread-Safe Queue and Reader-Writer Lock

A comprehensive implementation of thread-safe data structures in C using POSIX threading primitives, demonstrating concurrent programming concepts including mutual exclusion, condition variables, and synchronization policies.

## Overview

This project contains two core components:

### 1. **Thread-Safe Queue** (`queue.c` / `queue.h`)
A circular queue implementation that safely handles concurrent access from multiple threads using mutex and condition variables.

**Features:**
- Fixed-size circular buffer with wraparound
- Thread-safe push and pop operations
- Producer-consumer synchronization using condition variables
- Blocks pushing to a full queue and popping from an empty queue
- Automatic resource cleanup and initialization

**Key Components:**
- `queue_new()` - Initialize a new queue
- `queue_delete()` - Clean up queue resources
- `queue_push()` - Add element (blocks if queue is full)
- `queue_pop()` - Remove element (blocks if queue is empty)

### 2. **Reader-Writer Lock** (`rwlock.c` / `rwlock.h`)
A synchronization primitive that allows multiple concurrent readers or a single writer, with configurable priority policies.

**Features:**
- Multiple readers can access the resource simultaneously
- Writers have exclusive access
- Configurable priority policies
- Prevents reader starvation with a fairness threshold
- Efficient signaling with selective broadcasts

**Key Functions:**
- `rwlock_new()` - Create a new reader-writer lock with priority policy
- `rwlock_delete()` - Release lock resources
- `reader_lock()` / `reader_unlock()` - Read access control
- `writer_lock()` / `writer_unlock()` - Write access control

## Building

```bash
make               # Build object files
make format        # Format code with clang-format
make clean         # Remove generated files
```

The project uses:
- **Compiler**: Clang with strict warning flags
- **Threading**: POSIX pthreads library
- **Code Style**: Enforced via clang-format

## Technical Details

### Synchronization Primitives Used
- **Mutexes** - Protect shared state and ensure atomic operations
- **Condition Variables** - Enable efficient thread waiting and signaling
- **Thread-safe Operations** - Lock-based synchronization patterns

### Data Structures

**Queue Structure:**
```
- void_arr: Dynamic array holding void pointers
- starter/back: Indices for circular buffer management
- max_size/size: Capacity and current element count
- q_mutex: Mutual exclusion lock
- conditional_emp/conditional_full: Synchronization signals
```

**Reader-Writer Lock Structure:**
```
- reading_readers: Count of active readers
- writing_writers: Count of active writers
- inline_readers/writers: Count of waiting readers/writers
- reads_since_writer: Fairness counter to prevent starvation
- priority: Policy for reader/writer preference
```

## Usage Example

```c
// Queue usage
queue_t *q = queue_new(10);
int *value = malloc(sizeof(int));
*value = 42;
queue_push(q, value);

int *retrieved;
queue_pop(q, (void **)&retrieved);
free(retrieved);
queue_delete(&q);

// Reader-Writer lock usage
rwlock_t *rw = rwlock_new(READER_PRIORITY, 5);
reader_lock(rw);
// ... read shared data ...
reader_unlock(rw);
rwlock_delete(&rw);
```

## References

- Operating Systems: Principles and Practice v2 - https://www.kea.nu/files/textbooks/ospp/osppv2.pdf
- Oracle Solaris Threading - https://docs.oracle.com/cd/E19455-01/806-5257/6je9h032u/index.html
- POSIX Threads Tutorial - https://youtu.be/7zI_4CKk-3Y
- Man pages for pthread functions
- Stack Overflow community resources

## Notes

- All operations are designed to be thread-safe
- Memory is dynamically allocated and must be freed explicitly
- The circular queue uses modulo arithmetic for efficient wraparound
- Reader-writer lock implements a fairness mechanism to prevent writer starvation
