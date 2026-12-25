#include <iostream>
#include "cpu.h"
#include "thread.h"
#include "mutex.h"
#include "cv.h"

using std::cout;
using std::endl;

void parent (uintptr_t) {

    cout << "before" << endl;
    thread::yield();
    cout << "middle" << endl;
    thread::yield();
    cout << "after" << endl;
}

int main () {

    cpu::boot(1, parent, 0, false, false, 0);
}