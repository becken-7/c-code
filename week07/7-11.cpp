#include <iostream>
using namespace std;

class BaseClass
{
public:
    void fn1() { cout << "BaseClass::fn1()" << endl; }
    void fn2() { cout << "BaseClass::fn2()" << endl; }

    virtual ~BaseClass() = default;
};

class DerivedClass : public BaseClass
{
public:

    void fn1() { cout << "DerivedClass::fn1()" << endl; }
    void fn2() { cout << "DerivedClass::fn2()" << endl; }
};

class VBase
{
public:
    virtual void fn1() { cout << "VBase::fn1()" << endl; }
    virtual void fn2() { cout << "VBase::fn2()" << endl; }
    virtual ~VBase() = default;
};

class VDerived : public VBase
{
public:
    void fn1() override { cout << "VDerived::fn1()" << endl; }
    void fn2() override { cout << "VDerived::fn2()" << endl; }
};

int main()
{
    DerivedClass obj;

    cout << "1) 用 DerivedClass 对象直接调用：" << endl;
    obj.fn1();
    obj.fn2();

    cout << "2) 用 BaseClass* 指向派生类对象：" << endl;
    BaseClass *pb = &obj;
    pb->fn1();
    pb->fn2();

    cout << "3) 用 DerivedClass* 指向派生类对象：" << endl;
    DerivedClass *pd = &obj;
    pd->fn1();
    pd->fn2();

    cout << "4) 通过对象强行调用被隐藏的基类版本（类名 + ::）：" << endl;
    obj.BaseClass::fn1();
    obj.BaseClass::fn2();

    cout << "5) 对比：基类函数加 virtual 后，基类指针也调用派生类版本：" << endl;
    VDerived vobj;
    VBase *vb = &vobj;
    vb->fn1();
    vb->fn2();

    return 0;
}
