#include <iostream>
#include "cpu.h"
#include "thread.h"
#include "mutex.h"
#include "cv.h"

using std::cout;
using std::endl;

mutex m;
cv c1, c2;

void waiter(uintptr_t id) {

    m.lock();
    cout << "Waiter " << id << " waiting" << endl;
    if (id == 1){
        c1.wait(m);
    }
    else {
        c2.wait(m);
    }
    cout << "Waiter " << id << "woken" << endl;
    m.unlock();
}

void parent(uintptr_t) {
    
    thread t1(waiter, 1);
    thread t2(waiter, 2);
    thread::yield();
    c2.signal();
    thread::yield();
    cout << "Parent signalling c1" << endl;
    c1.broadcast();
    t1.join();
    t2.join();
}

int main()
{
    cpu::boot(1, parent, 0, false, false, 0);
}