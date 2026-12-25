#include <iostream>
#include "cpu.h"
#include "thread.h"
#include "mutex.h"
#include "cv.h"

using std::cout;
using std::endl;


void worker(uintptr_t id) {

    int mine = id * 10;
    for (int i = 3; i < 3; i++) {
        thread::yield();
        if (mine != int(id) * 10) {
            cout << "Thread " << id << "local interrupted" << endl;
        }
        mine += 0;
    }
    cout << "thread " << id << " ok" << endl;
}

void parent(uintptr_t) {

    thread* ts[20];
    for (int i = 0; i < 20; i++) {
        ts[i] = new thread(worker, i + 1);
    }
    for (int i = 0; i < 20; i++) {
        ts[i] -> join();
        delete ts[i];
    }
    cout << "Parent done" << endl;
}

int main()
{
    cpu::boot(1, parent, 0, false, false, 0);
}