#include <iostream>
#include "5-13_classes.h"
using namespace std;

int main()
{
    X x(0);
    Y y;
    Z z;

    cout << "初始值        i = " << x.get() << endl;

    y.g(&x);
    cout << "y.g(&x) 后    i = " << x.get() << endl;

    z.f(&x);
    cout << "z.f(&x) 后    i = " << x.get() << endl;

    h(&x);
    cout << "h(&x) 后      i = " << x.get() << endl;

    return 0;
}
