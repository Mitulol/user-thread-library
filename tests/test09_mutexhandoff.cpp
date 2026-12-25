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

void parent(uintptr_t) {

    m.lock();
    thread t(waiter, 0);
    thread::yield();
    m.unlock();
    cout << "Parent unlocked" << endl;
    m.lock();
    cout << "Parent relocked" << endl;
    m.unlock();
}

int main() {

    cpu::boot(1, parent, 0, false, false, 0);
}