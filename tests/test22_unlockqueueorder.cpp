#include <iostream>
#include "cpu.h"
#include "thread.h"
#include "mutex.h"
#include "cv.h"

using std::cout;
using std::endl;

mutex m;

void waiter(uintptr_t) {

    m.lock();
    cout << "Waiter has mutex" << endl;
    m.unlock();
}

void other(uintptr_t){

    cout << "Other ran" << endl;
}

void parent(uintptr_t){

    m.lock();
    thread w(waiter, 0);
    thread::yield();
    thread o(other, 0);
    m.unlock();
    cout << "Parent unlocked" << endl;
    w.join();
    o.join();
}

int main()
{
    cpu::boot(1, parent, 0, false, false, 0);
}