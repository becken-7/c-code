#include <iostream>
#include <string>
#include <cctype>
using namespace std;

int countLetters(const string &s) {
    int count = 0;
    for (unsigned char ch : s) {
        if (isalpha(ch)) {
            ++count;
        }
    }
    return count;
}

int main() {
    string sentence;
    cout << "请输入一条英文句子: ";
    getline(cin, sentence);
    cout << "字母个数: " << countLetters(sentence) << endl;
    return 0;
}
