/*
 * thread.h -- interface to the thread library
 *
 * This file should be included by the thread library and by application
 * programs that use the thread library.
 * 
 * You may add new variables and functions to this class.
 *
 * Do not modify any of the given variable or function declarations.
 */

#pragma once

#include <cstdint>
#include <deque>
#include <memory>
#include <ucontext.h>

#include "cpu.h"

#if !defined(__cplusplus) || __cplusplus < 202000L
#error Please configure your compiler to use C++20 or higher
#endif

#if !defined(__clang__) && defined(__GNUC__) && __GNUC__ < 12
#error Please use g++ version 12 or higher
#endif

#if defined(__clang__) && defined(__clang_major__) && __clang_major__ < 16
#error Please use clang++ version 16 or higher
#endif

static constexpr unsigned int STACK_SIZE=262144;// size of each thread's stack in bytes

using thread_startfunc_t = void (*)(uintptr_t);

class thread {
public:
    thread(thread_startfunc_t func, uintptr_t arg); // create a new thread
    ~thread();

    void join();                                // wait for this thread to finish

    static void yield();                        // yield the CPU

    /*
     * Disable the copy constructor and copy assignment operator.
     */
    thread(const thread&) = delete;
    thread& operator=(const thread&) = delete;

    /*
     * Move constructor and move assignment operator.  Implementing these is
     * optional in Project 2.
     */
    thread(thread&&);
    thread& operator=(thread&&);

    std::shared_ptr<struct thread_state> state;
};

struct thread_state {
    std::unique_ptr<ucontext_t> ctx;
    std::unique_ptr<char[]> stack;
    bool finished = false;
    std::deque<std::shared_ptr<thread_state>> joiners;
};

extern std::deque<std::shared_ptr<thread_state>> ready_queue;
extern std::shared_ptr<thread_state> current;
extern std::shared_ptr<thread_state> finished_thread;

class interrupt_guard {

    public:

        interrupt_guard() {

            assert_interrupts_enabled();
            cpu::interrupt_disable();
        }

        ~interrupt_guard() {
            
            cpu::interrupt_enable();
        }

        interrupt_guard(const interrupt_guard&) = delete;

        interrupt_guard& operator=(const interrupt_guard&) = delete;
};

std::shared_ptr<thread_state> make_thread(thread_startfunc_t func, uintptr_t arg);
void switch_to_next();
