#include <iostream>
#include "cpu.h"
#include "thread.h"
#include "mutex.h"
#include "cv.h"

using std::cout;
using std::endl;

void child(uintptr_t i) {

    for (int i = 0; i < 3; i++) {

        cout << "child step" << i << endl;
        thread::yield();
    }
    cout << "child done" << endl;
}

void parent(uintptr_t) {
    
    thread t(child, 0);
    t.join();
    cout << "Joined" << endl;
}

int main() {

    cpu::boot(1, parent, 0, false, false, 0);
}