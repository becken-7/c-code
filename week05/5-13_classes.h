#ifndef CLASSES_H
#define CLASSES_H

class X;

class Y
{
public:
    void g(X* x);
};

class Z
{
public:
    void f(X* x);
};

void h(X* x);

class X
{
private:
    int i;
public:
    X(int v = 0) : i(v) {}
    int get() const { return i; }
    friend void Y::g(X*);
    friend class Z;
    friend void h(X*);
};

inline void Y::g(X* x) { x->i += 1;  }
inline void Z::f(X* x) { x->i += 5;  }
inline void h(X* x)    { x->i += 10; }

#endif
