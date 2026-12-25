#include <iostream>
#include "cpu.h"
#include "thread.h"
#include "mutex.h"
#include "cv.h"

using std::cout;
using std::endl;

thread* self;

void child(uintptr_t){

    cout << "Child joining itself" << endl;
    self -> join();
    cout << "Never printed" << endl;
}

void other(uintptr_t){

    cout << "Other ran" << endl;
}

void parent(uintptr_t) {

    self = new thread(child, 0);
    thread t(other, 0);
    thread::yield();
    cout << "Parent done" << endl;
}

int main()
{
    cpu::boot(1, parent, 0, false, false, 0);
}