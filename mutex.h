/*
 * mutex.h -- interface to the mutex class
 *
 * You may add new variables and functions to this class.
 *
 * Do not modify any of the given variable or function declarations.
 */

#pragma once

#include <deque>
#include <memory>

#include "thread.h"

class mutex {
public:
    mutex();
    ~mutex();

    void lock();
    void unlock();

    /*
     * Disable the copy constructor and copy assignment operator.
     */
    mutex(const mutex&) = delete;
    mutex& operator=(const mutex&) = delete;

    /*
     * Move constructor and move assignment operator.  Implementing these is
     * optional in Project 2.
     */
    mutex(mutex&&);
    mutex& operator=(mutex&&);

    void release();

    bool locked = false;
    std::shared_ptr<thread_state> owner;
    std::deque<std::shared_ptr<thread_state>> waiters;
};
