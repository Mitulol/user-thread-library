#include <iostream>
#include "cpu.h"
#include "thread.h"
#include "mutex.h"
#include "cv.h"

using std::cout;
using std::endl;

void leaf(uintptr_t id){

    cout << "Leaf" << id << endl;
    thread::yield();
    cout << "leaf " << id << "end" << endl;
}

void middle(uintptr_t id){

    thread a(leaf, id * 10 + 1);
    thread b(leaf, id * 10 + 2);
    a.join();
    b.join();
    cout << "Middle " << id << "done" << endl;
}

void parent(uintptr_t) {

    thread m1(middle, 1);
    thread m2(middle, 2);
    m1.join();
    m2.join();
    cout << "Parent done" << endl;
}

int main()
{
    cpu::boot(1, parent, 0, false, false, 0);
}