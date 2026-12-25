// Code for cpu class
#include <cassert>

#include "cpu.h"
#include "thread.h"

static void timer_interrupt_handler() {
    thread::yield();
}

cpu::cpu(thread_startfunc_t func, uintptr_t arg) {

    assert_interrupts_disabled();
    interrupt_vector_table[cpu::TIMER] = timer_interrupt_handler;

    if (func == nullptr) {
        while (true) {
            cpu::interrupt_enable_suspend();
            cpu::interrupt_disable();
        }
    }

    current = make_thread(func, arg);
    setcontext(current->ctx.get());
    assert(false);
}