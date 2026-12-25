#include <iostream>
#include "cpu.h"
#include "thread.h"
#include "mutex.h"
#include "cv.h"

using std::cout;
using std::endl;

void child (uintptr_t id ) {

    cout << "Child " << id << "ran" << endl;
}

void parent (uintptr_t) {

    thread t1(child, 1);
    thread t2(child, 2);
    cout << "Parent created both children" << endl;
    thread::yield();
    cout << "Parent continued" << endl;
}

int main() {

    cpu::boot(1, parent, 0, false, false, 0);
}