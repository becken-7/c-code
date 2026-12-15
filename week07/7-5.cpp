#include <iostream>
#include <string>
using namespace std;

const double PI = 3.14159265358979323846;

class Shape
{
public:
    explicit Shape(const string &n = "Shape") : name(n) {}
    virtual ~Shape() = default;
    virtual double getArea() const { return 0.0; }
    void show() const
    {
        cout << name << " 的面积 = " << getArea() << endl;
    }

protected:
    string name;
};

class Rectangle : public Shape
{
public:
    Rectangle(double w, double h) : Shape("Rectangle"), width(w), height(h) {}
    double getArea() const override { return width * height; }
    double getWidth() const { return width; }
    double getHeight() const { return height; }

protected:
    double width, height;
};

class Circle : public Shape
{
public:
    explicit Circle(double r) : Shape("Circle"), radius(r) {}
    double getArea() const override { return PI * radius * radius; }

private:
    double radius;
};

class Square : public Rectangle
{
public:
    explicit Square(double side) : Rectangle(side, side)
    {
        name = "Square";
    }

};

int main()
{
    Rectangle rect(4, 5);
    Circle circle(2);
    Square square(3);

    rect.show();
    circle.show();
    square.show();

    cout << "\n-- 通过 Shape* 统一调用 --" << endl;
    Shape *shapes[3] = {&rect, &circle, &square};
    for (const Shape *p : shapes)
    {
        cout << "Shape* -> area = " << p->getArea() << endl;
    }

    return 0;
}
