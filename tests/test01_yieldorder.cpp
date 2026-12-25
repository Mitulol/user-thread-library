#include <iostream>
#include "cpu.h"
#include "thread.h"
#include "mutex.h"
#include "cv.h"

using std::cout;
using std::endl;

void worker(uintptr_t id) {
    for (int i = 0; i < 3; i++) {
        cout << "thread" << id << " step " << i << endl;
        thread::yield();
    }
}

void parent(uintptr_t id) {
    thread t1(worker, 1);
    thread t2(worker, 2);
    worker(0);
}

int main() {
    cpu::boot(1, parent, 0, false, false, 0);
}