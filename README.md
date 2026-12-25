# User-Level Thread Library (C++20, Linux, ucontext)

Threads, mutexes and condition variables on a simulated single CPU.

## What it does
- FIFO scheduling with preemption from timer interrupts
- `join` and `yield`, mutexes and condition variables
- Interrupt masking to make synchronization operations atomic

## Build and test
```sh
cmake -B build && cmake --build build
./build/test08_mutexfifo
```

## Layout
`thread.cpp`, `mutex.cpp`, `cv.cpp` and `cpu.cpp` are the implementation and `tests/` holds 22 test programs. The `libcpu*.o` libraries and `cpu.h` are provided support files that I did not write.

## Author
Mitul Goel | [GitHub](https://github.com/Mitulol) | [LinkedIn](https://www.linkedin.com/in/mitul-goel)  
B.S.E. Computer Science, University of Michigan

Private repository: please do not redistribute.
