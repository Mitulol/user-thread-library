// Code for cv class
#include <cassert>

#include "cv.h"
#include "thread.h"

cv::cv() {
}

cv::~cv() {
}

void cv::wait(mutex& m) {
    {
        interrupt_guard guard;

        assert_interrupts_disabled();

        waiters.push_back(current);

        try {
            m.release();
        }
        catch (...) {
            waiters.pop_back();
            throw;
        }
        switch_to_next();
    }

    m.lock();    
}

void cv::signal() {

    interrupt_guard guard;

    if (!waiters.empty()) {
        ready_queue.push_back(waiters.front());
        waiters.pop_front();
    }
}

void cv::broadcast() {

    interrupt_guard guard;

    while (!waiters.empty()) {
        ready_queue.push_back(waiters.front());
        waiters.pop_front();
    }

    // for (auto& waiter: waiters) {
    //     ready_queue.push_back(std::move(waiter));
    // }
    // waiters.clear();
}
