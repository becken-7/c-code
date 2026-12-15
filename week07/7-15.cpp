#include <iostream>
using namespace std;

struct Base1 { int x; };
struct Base2 { float y; };
struct Derived : Base1, Base2 {};

int main()
{
    Derived *pd = new Derived;
    pd->x = 1;
    pd->y = 2.0f;

    void *pv = pd;
    Base2 *bad = static_cast<Base2 *>(pv);
    Base2 *ok1 = pd;
    Base2 *ok2 = static_cast<Base2 *>(pd);

    cout << "pd          = " << pd << endl;
    cout << "bad(void*)  = " << bad << "  <-- 与 pd 相同，偏移丢了" << endl;
    cout << "ok (Base2*) = " << ok1 << endl;
    cout << "ok1 == ok2 ? " << (ok1 == ok2 ? "yes" : "no") << endl;

    cout << "pd->y       = " << pd->y << endl;
    cout << "bad->y      = " << bad->y << "  <-- 把 Base1::x 的 4 字节当成 float 读" << endl;
    cout << "ok1->y      = " << ok1->y << endl;

    delete pd;

    return 0;
}
