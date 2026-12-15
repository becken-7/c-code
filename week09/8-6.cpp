
#include <iostream>
#include <iomanip>
using namespace std;

const double PI = 3.14159265358979323846;


class Shape {
public:
    virtual ~Shape() {}                     
    virtual double getArea() const = 0;     
    virtual double getPerim() const = 0;    
    virtual void show() const {             
        cout << "面积 = " << getArea() << "，周长 = " << getPerim() << endl;
    }
};

class Rectangle : public Shape {
public:
    Rectangle(double w = 0, double h = 0) : width(w), height(h) {}
    double getArea() const override { return width * height; }
    double getPerim() const override { return 2 * (width + height); }
private:
    double width, height;
};

class Circle : public Shape {
public:
    explicit Circle(double r = 0) : radius(r) {}
    double getArea() const override { return PI * radius * radius; }
    double getPerim() const override { return 2 * PI * radius; }
private:
    double radius;
};

int main() {
    cout << fixed << setprecision(4);
    Rectangle rect(4, 5);
    Circle circle(2);

    cout << "=== 直接用派生类对象调用 ===" << endl;
    cout << "Rectangle(4,5): ";
    rect.show();
    cout << "Circle(2): ";
    circle.show();

    cout << "\n=== 通过基类指针调用（动态多态）===" << endl;
    Shape* shapes[2] = {&rect, &circle};
    const char* names[2] = {"Rectangle(4,5)", "Circle(2)"};
    for (int i = 0; i < 2; ++i) {
        cout << names[i] << " -> getArea() = " << shapes[i]->getArea()
             << ", getPerim() = " << shapes[i]->getPerim() << endl;
    }

    cout << "\n=== 通过基类引用调用 ===" << endl;
    Shape& ref = circle;
    cout << "Circle(2): ";
    ref.show();

    cout << "\n=== new 出的派生对象由基类指针释放（虚析构）===" << endl;
    Shape* p = new Rectangle(3, 6);
    cout << "Rectangle(3,6): ";
    p->show();
    delete p;
    return 0;
}
