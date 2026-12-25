// Code for mutex class
#include <cassert>
#include <stdexcept>

#include "mutex.h"
#include "thread.h"

mutex::mutex() {
}

mutex::~mutex() {
}

void mutex::lock() {

    interrupt_guard guard;

    if (!locked) {
        locked = true;
        owner = current;
        return;
    }

    assert(current);
    waiters.push_back(current);
    switch_to_next();
    assert(locked && owner == current);
}

void mutex::unlock() {

    interrupt_guard guard;

    release();

    // if (!locked || owner != current) {
    //     throw std::runtime_error("Unlock of a mutex not held by this thread.");
    // }

    // if (waiters.empty()) {
    //     locked = false;
    //     owner. reset();
    // }
    // else {
    //     owner = std::move(waiters.front());
    //     waiters.pop_front();
    //     ready_queue.push_back(owner);
    // }
}

void mutex::release() {

    assert_interrupts_disabled();

    if (!locked || owner != current) {
        throw std::runtime_error("Unlock of a mutex not held by this thread.");

    }

    if (waiters.empty()) {
        locked =  false;
        owner.reset();
    }
    else {

        ready_queue.push_back(waiters.front());
        owner = std::move(waiters.front());
        waiters.pop_front();
        assert(locked && owner);
    }
}
