
#include <iostream>
using namespace std;
class Point {
public:
    Point(int xx = 0, int yy = 0) : x(xx), y(yy) {}

    
    Point& operator++() {
        ++x; ++y;
        return *this;
    }
    Point& operator--() {
        --x; --y;
        return *this;
    }

    
    Point operator++(int) {
        Point old(*this);
        ++(*this);            
        return old;
    }
    Point operator--(int) {
        Point old(*this);
        --(*this);
        return old;
    }

    friend ostream& operator<<(ostream& os, const Point& p) {
        os << "(" << p.x << ", " << p.y << ")";
        return os;
    }

private:
    int x, y;
};

int main() {
    Point p(1, 1);
    cout << "初始 p = " << p << endl;

    cout << "\n--- 前缀 ++：先自增，表达式的值是自增后的对象 ---" << endl;
    cout << "++p 的结果 = " << ++p << endl;
    cout << "此时 p = " << p << endl;
    cout << "++++p 的结果 = " << ++++p << "（前缀返回引用，可连续自增）" << endl;
    cout << "此时 p = " << p << endl;

    cout << "\n--- 后缀 ++：表达式的值是自增前的旧值 ---" << endl;
    cout << "p++ 的结果 = " << p++ << endl;
    cout << "此时 p = " << p << endl;

    cout << "\n--- 前缀 -- / 后缀 -- ---" << endl;
    cout << "--p 的结果 = " << --p << endl;
    cout << "此时 p = " << p << endl;
    cout << "p-- 的结果 = " << p-- << endl;
    cout << "此时 p = " << p << endl;
    Point& r = ++p;
    r = Point(10, 20);       
    cout << "\n前缀返回的是原对象的引用：修改引用后 p = " << p << endl;

    return 0;
}
