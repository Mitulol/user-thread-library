#include <iostream>
#include "cpu.h"
#include "thread.h"
#include "mutex.h"
#include "cv.h"

using std::cout;
using std::endl;

mutex m;
cv c;

void waiter(uintptr_t id) {

    m.lock();
    cout << "Waiter " << id << " waiting" << endl;
    c.wait(m);
    cout << "Waiter " << id << "woken" << endl;
    m.unlock();
}

void parent(uintptr_t) {

    thread t1(waiter, 1);
    thread t2(waiter, 2);
    thread t3(waiter, 3);

    thread::yield();

    c.signal();
    c.signal();

    thread::yield();
    cout << "Parent signalling third" << endl;

    c.signal();

    t1.join();
    t2.join();
    t3.join();
}

int main() {

    cpu::boot(1, parent, 0, false, false, 0); 
}