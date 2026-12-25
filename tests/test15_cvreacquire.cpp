#include <iostream>
#include "cpu.h"
#include "thread.h"
#include "mutex.h"
#include "cv.h"

using std::cout;
using std::endl;

mutex m;
cv c;

void waiter(uintptr_t) {

    m.lock();
    cout << "Waiter waiting" << endl;
    c.wait(m);
    cout << "Waiter woken and holds mutex" << endl;
    m.unlock();
}

void parent(uintptr_t) {

    thread t(waiter, 0);
    thread::yield();
    m.lock();
    cout << "Parent got mutex while waiter waits" << endl;
    c.signal();
    cout << "Parent signaled" << endl;
    thread::yield();
    cout << "Parent unlocking" << endl;
    m.unlock();
    t.join();
}

int main()
{
    cpu::boot(1, parent, 0, false, false, 0);
}