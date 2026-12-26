#include <iostream>
using namespace std;

long long gcd(long long a, long long b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b != 0) {
        long long r = a % b;
        a = b;
        b = r;
    }
    return a;
}

long long lcm(int a, int b) {
    if (a == 0 || b == 0) return 0;
    long long m = a / gcd(a, b) * b;
    return m < 0 ? -m : m;
}

int main() {
    int x, y;
    if (!(cin >> x >> y)) return 1;
    cout << gcd(x, y) << " " << lcm(x, y) << endl;
    return 0;
}
