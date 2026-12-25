#include <iostream>
#include "cpu.h"
#include "thread.h"
#include "mutex.h"
#include "cv.h"

using std::cout;
using std::endl;

void child (uintptr_t) {

    cout << "Child ran" << endl;
}

void parent(uintptr_t){

    thread t(child, 0);
    thread::yield();
    cout << "Child should be finished" << endl;
    t.join();
    cout << "Joined once" << endl;
    t.join();
    cout << "Joined twice" << endl;
}

int main() {

    cpu::boot(1, parent, 0, false, false, 0);
}