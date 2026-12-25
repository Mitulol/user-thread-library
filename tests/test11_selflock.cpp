#include <iostream>
#include "cpu.h"
#include "thread.h"
#include "mutex.h"
#include "cv.h"

using std::cout;
using std::endl;

mutex m;

void child(uintptr_t) {

    cout << "Child ran" << endl;
}

void parent(uintptr_t) {

    m.lock();
    cout << "Locked once" << endl;
    thread t(child, 0);
    m.lock();
    cout << "Never printed" << endl;
}

int main() {

    cpu::boot(1, parent, 0, false, false, 0);
}