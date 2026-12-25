# User-Level Thread Library (C++20, Linux, ucontext)

Threads, mutexes and condition variables built from scratch in user space, on a simulated single CPU with timer interrupts.

## Features
- `thread` with `join` and `yield`, `mutex`, and `cv` with `wait`, `signal` and `broadcast`
- Preemption from timer interrupts
- FIFO order for the ready queue, mutex waiters, condition variable waiters and joiners
- Errors reported as exceptions: unlocking a mutex you do not hold throws `std::runtime_error`, and allocation failure surfaces as `std::bad_alloc`

## Design
A thread is a `ucontext_t`, a 256 KiB stack and a list of joiners. Exactly one thread is current, and every other one sits on exactly one queue:

```
            create                      switch_to_next()
   thread ----------> ready queue ---------------------------> running
                        ^                                         |
                        |  unlock / signal / thread exit          |  lock / wait / join
                        +----- mutex, cv or joiner queue <--------+
```
- **Atomicity.** An RAII `interrupt_guard` disables interrupts inside the library and restores them on every exit path, including exceptions. User code always runs with interrupts on.
- **Lock handoff.** `unlock` gives the mutex directly to the first waiter, so a late arrival cannot take it first.
- **`cv::wait`.** Joining the wait queue and releasing the mutex happen with interrupts off, so a signal cannot slip between them. The woken thread then queues for the mutex again. There are no spurious wakeups.
- **Stack cleanup.** A finishing thread cannot free the stack it is running on, so the next thread to run frees it.
- **Lifetimes.** Thread state is reference counted: destroying a `thread` object does not stop the thread, and you can join one that has already finished.
- **Idle.** With nothing left to run (including after a deadlock), the CPU suspends and the program exits.

**Scope:** one CPU. Multiprocessor support is not implemented.

## Build and run
```sh
cmake -B build && cmake --build build
./build/test08_mutexfifo
```
```
Parent unlocking
Worker1 has mutex
Worker2 has mutex
Worker3 has mutex
All CPUs suspended.  Exiting.
```

## Tests
22 programs in `tests/`, each aimed at one behavior and named for it: yield and creation order, join before and after exit, FIFO mutex and cv wakeups, handoff, unlock errors, self-lock and self-join deadlocks, exiting while holding a lock, and many threads at once.

## Layout
`thread.cpp`, `mutex.cpp`, `cv.cpp` and `cpu.cpp` are the implementation. The `libcpu*.o` hardware simulation and `cpu.h` are provided course files. `mutex.h`, `cv.h` and `thread.h` started from course declarations that I extended.

## Author
Mitul Goel | [GitHub](https://github.com/Mitulol) | [LinkedIn](https://www.linkedin.com/in/mitul-goel)  
B.S.E. Computer Science, University of Michigan

Private repository: please do not redistribute.
