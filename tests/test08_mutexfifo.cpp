#include <iostream>
#include "cpu.h"
#include "thread.h"
#include "mutex.h"
#include "cv.h"

using std::cout;
using std::endl;

mutex m;

void worker(uintptr_t id) {

    m.lock();
    cout << "Worker" << id << " has mutex" << endl;
    m.unlock();
}

void parent(uintptr_t) {

    m.lock();
    thread t1(worker, 1);
    thread t2(worker, 2);
    thread t3(worker, 3);
    
    thread::yield();
    cout << "Parent unlocking" << endl;
    m.unlock();

    t1.join();
    t2.join();
    t3.join();
}

int main() {

    cpu::boot(1, parent, 0, false, false, 0);
}