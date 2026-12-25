#include <iostream>
#include "cpu.h"
#include "thread.h"
#include "mutex.h"
#include "cv.h"

using std::cout;
using std::endl;

thread* target;

void slow(uintptr_t) {

    cout << "Slow start" << endl;
    thread::yield();
    cout << "Slow end" << endl;
}

void joiner(uintptr_t id) {

    target -> join();
    cout << "joiner" << id << "done" << endl;
}

void parent(uintptr_t) {

    target = new thread(slow, 0);
    thread j1(joiner, 1);
    thread j2(joiner, 2);
    thread j3(joiner, 3);

    j1.join();
    j2.join();
    j3.join();
    
    cout << "All joined" << endl;
}

int main() {

    cpu::boot(1, parent, 0, false, false, 0);
}