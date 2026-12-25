#include <iostream>
#include "cpu.h"
#include "thread.h"
#include "mutex.h"
#include "cv.h"

using std::cout;
using std::endl;

mutex m;
cv c;

void parent(uintptr_t) {

    {
        try{
            c.wait(m);
            cout << "Wait returned" << endl;        
        }
        catch(std::runtime_error&) {
            cout << "Caught" << endl;
        }
        cout << "Parent done" << endl;
    }
}

int main()
{
    cpu::boot(1, parent, 0, false, false, 0);
}