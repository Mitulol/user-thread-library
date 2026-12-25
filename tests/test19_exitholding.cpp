#include <iostream>
#include "cpu.h"
#include "thread.h"
#include "mutex.h"
#include "cv.h"

using std::cout;
using std::endl;

mutex m;

void holder(uintptr_t){

    m.lock();
    cout << "Holder exiting with mutex" << endl;
}

void parent(uintptr_t) {

    thread t(holder, 0);
    t.join();
    cout << "Joined holder" << endl;
    try{
        m.unlock();
        cout << "No exception" << endl;
    }
    catch (std::runtime_error&) {
        cout << "Caught" << endl;
    }
    m.lock();
    cout << "Never printed" << endl;
}

int main()
{
    cpu::boot(1, parent, 0, false, false, 0);
}