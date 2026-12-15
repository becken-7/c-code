#include <iostream>
using namespace std;

const double PI = 3.14159265358979323846;

class SimpleCircle {
private:
    int *itsRadius;
public:

    SimpleCircle()          { itsRadius = new int(0); }
    SimpleCircle(int r)     { itsRadius = new int(r); }

    SimpleCircle(const SimpleCircle &c) {
        itsRadius = new int(*(c.itsRadius));
    }

    SimpleCircle& operator=(const SimpleCircle &c) {
        if (this != &c) {
            *itsRadius = *(c.itsRadius);
        }
        return *this;
    }

    ~SimpleCircle() { delete itsRadius; }

    int    getRadius()    const { return *itsRadius; }
    void   setRadius(int r)    { *itsRadius = r; }
    double getArea()      const { return PI * (*itsRadius) * (*itsRadius); }
    double getPerimeter() const { return 2 * PI * (*itsRadius); }
    void   print()        const {
        cout << "半径=" << *itsRadius
             << "  面积=" << getArea()
             << "  周长=" << getPerimeter() << endl;
    }
};

int main() {
    SimpleCircle c1;
    SimpleCircle c2(5);
    SimpleCircle c3(c2);
    SimpleCircle c4;
    c4 = c2;

    cout << "c1: "; c1.print();
    cout << "c2: "; c2.print();
    cout << "c3(由c2拷贝): "; c3.print();
    cout << "c4(由c2赋值): "; c4.print();

    c1.setRadius(3);
    cout << "把 c1 半径改为 3: "; c1.print();
    cout << "c1.getRadius() = " << c1.getRadius() << endl;

    c2.setRadius(10);
    cout << "把 c2 半径改为 10 之后：" << endl;
    cout << "  c2: "; c2.print();
    cout << "  c3: "; c3.print();
    cout << "  c4: "; c4.print();

    return 0;
}
