#include <iostream>
#include "cpu.h"
#include "thread.h"
#include "mutex.h"
#include "cv.h"

using std::cout;
using std::endl;

mutex m;

void holder(uintptr_t) {

    m.lock();
    thread::yield();
    cout << "Holder unlocking" << endl;
    m.unlock();
}

void parent(uintptr_t) {

    try{
        m.unlock();
        cout << "No exception (unheld)" << endl;
    }
    catch(std::runtime_error&) {
        cout << "Caught (unheld)" << endl;
    }

    thread t(holder, 0);
    thread::yield();

    try{
        m.unlock();
        cout << "No exception (other thread holds)" << endl;
    }
    catch (std::runtime_error&) {
        cout << "caught (other thread holds)" << endl;
    }
    t.join();
}

int main() {

    cpu::boot(1, parent, 0, false, false, 0);
}