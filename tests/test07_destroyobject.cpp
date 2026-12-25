#include <iostream>
#include "cpu.h"
#include "thread.h"
#include "mutex.h"
#include "cv.h"

using std::cout;
using std::endl;

void child(uintptr_t) {

    for (int i = 0; i < 3; i++) {
        cout << "Child step" << endl;
        thread::yield();
    }
}

void parent(uintptr_t) {

    {
        thread t(child, 0);
    }
    cout << "Object destroyed" << endl;
    
    for (int i = 0; i < 4; i++){
        thread::yield();
    }

    cout << "Parent done" << endl;
}

int main() {

    cpu::boot(1, parent, 0, false, false, 0);
}