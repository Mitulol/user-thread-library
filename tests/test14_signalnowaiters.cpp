#include <iostream>
#include "cpu.h"
#include "thread.h"
#include "mutex.h"
#include "cv.h"

using std::cout;
using std::endl;

mutex m;
cv c;

void waiter (uintptr_t) {

    m.lock();
    cout << "Waiter waiting" << endl;
    c.wait(m);
    cout << "Waiter woken" << endl;
    m.unlock();
}

void parent(uintptr_t) {

    c.signal();
    c.broadcast();
    thread t(waiter, 0);
    thread::yield();
    thread::yield();
    cout << "Parent signaling again" << endl;
    c.signal();
    t.join();
}

int main() {

    cpu::boot(1, parent, 0, false, false, 0);
}