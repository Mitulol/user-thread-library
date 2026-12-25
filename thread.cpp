// Code for thread library and thread class

#include <cassert>
#include <cstdlib>

#include "thread.h"

std::deque<std::shared_ptr<thread_state>> ready_queue;
std::shared_ptr<thread_state> current;
std::shared_ptr<thread_state> finished_thread;

static void free_finished_thread() {
    if (finished_thread) {
        assert(finished_thread -> finished);
        finished_thread -> stack.reset();
        finished_thread -> ctx.reset();
        finished_thread.reset();
    }
}

static void thread_exit() {
    assert_interrupts_disabled();

    current -> finished = true;
    for (auto& joiner : current -> joiners) {
        ready_queue.push_back(std::move(joiner));
    }
    current -> joiners.clear();
    finished_thread = std::move(current);

    if (ready_queue.empty()) {
        cpu::interrupt_enable_suspend();
        assert(false);
    }

    current = std::move(ready_queue.front());
    ready_queue.pop_front();
    setcontext(current -> ctx.get());
    assert(false);


    // finished_thread = std::move(current);

    // if (ready_queue.empty()) {
    //     cpu::interrupt_enable_suspend();
    //     assert(false);
    // }

    // current = std::move(ready_queue.front());
    // ready_queue.pop_front();
    // setcontext(current -> ctx.get());
    // assert(false);
}

static void thread_start(thread_startfunc_t func, uintptr_t arg){

    assert_interrupts_disabled();
    free_finished_thread();

    cpu::interrupt_enable();
    func(arg);
    cpu::interrupt_disable();

    thread_exit();
}

std::shared_ptr<thread_state> make_thread(thread_startfunc_t func, uintptr_t arg) {

    auto state = std::make_shared<thread_state>();
    state -> ctx = std::make_unique<ucontext_t>();
    state -> stack.reset(new char[STACK_SIZE]);

    makecontext(state -> ctx.get(), state -> stack.get(), STACK_SIZE,
                reinterpret_cast<void (*)()> (thread_start), 2, func, arg);
    return state;
}

void switch_to_next() {
    assert_interrupts_disabled();
    assert(current);

    if (ready_queue.empty()) {
        cpu::interrupt_enable_suspend();
        assert(false);
    }

    assert(ready_queue.front() && !ready_queue.front() -> finished);
    thread_state* previous = current.get();
    current = std::move (ready_queue.front());
    ready_queue.pop_front();

    swapcontext(previous -> ctx.get(), current -> ctx.get());

    assert_interrupts_disabled();
    free_finished_thread();
}

thread::thread(thread_startfunc_t func, uintptr_t arg) {
    interrupt_guard guard;

    state = make_thread(func, arg);
    ready_queue.push_back(state);
}

thread::~thread() {
}

void thread::join() {

    interrupt_guard guard;

    if (state -> finished) {
        return;
    }

    state -> joiners.push_back(current);
    switch_to_next();
}

void thread::yield() {

    interrupt_guard guard;

    if (ready_queue.empty()) {
        return;
    }
    ready_queue.push_back(current);
    switch_to_next();
}
