#include <iostream>
#include <string>
using namespace std;

void reverseRange(string &s, int left, int right) {
    if (left >= right) return;
    char t = s[left];
    s[left] = s[right];
    s[right] = t;
    reverseRange(s, left + 1, right - 1);
}

void reverse(string &s) {
    if (s.empty()) return;
    reverseRange(s, 0, static_cast<int>(s.size()) - 1);
}
int main() {
    string s;
    cout << "请输入一个字符串: ";
    getline(cin, s);
    cout << "原字符串: " << s << endl;
    reverse(s);
    cout << "倒序之后: " << s << endl;
    return 0;
}
