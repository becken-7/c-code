// 高级语言程序设计综合实验 · 14 课程排课系统　成梓和　2026302192078
#include "Scheduler.h"
#include <algorithm>
#include <charconv>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <tuple>
using namespace std;
namespace fs = std::filesystem;
int number(const string &text) {
    int value = 0;
    auto end = text.data() + text.size();
    auto res = from_chars(text.data(), end, value);
    if (res.ec != errc() || res.ptr != end || value < 0)
        throw runtime_error("请输入非负整数");
    return value;
}

template <class T> static void writeRow(map<int, T> &rows, int id, T value, bool replace) {
    if (replace && !rows.count(id))
        throw runtime_error("编号不存在");
    if (!replace && rows.count(id))
        throw runtime_error("编号重复");
    rows[id] = value;
}
// 文件读取和菜单录入共用字段校验，防止手改文件绕过检查。
void put(School &d, const string &line, bool replace) {
    istringstream in(line);
    vector<string> f;
    string x;
    while (getline(in, x, '|')) {
        if (x.empty() || x.size() > 120 || x.front() == ' ' || x.back() == ' ' ||
            x.find_first_of("\t\r\n") != string::npos)
            throw runtime_error("字段为空、首尾有空格或过长");
        f.push_back(x);
    }
    if (f.size() < 3 || line.back() == '|')
        throw runtime_error("字段缺失");
    int id = number(f[1]);
    if (!id)
        throw runtime_error("编号从1开始");
    if (f[0] == "T" && f.size() == 3)
        writeRow(d.teachers, id, f[2], replace);
    else if (f[0] == "G" && f.size() == 4)
        writeRow(d.groups, id, Group{f[2], number(f[3])}, replace);
    else if (f[0] == "R" && f.size() == 5)
        writeRow(d.rooms, id, Room{f[2], number(f[3]), f[4]}, replace);
    else if (f[0] == "S" && f.size() == 4)
        writeRow(d.slots, id, Slot{number(f[2]), number(f[3])}, replace);
    else if (f[0] == "C" && f.size() == 9)
        writeRow(d.courses, id,
                 Course{f[2], number(f[3]), number(f[4]), number(f[5]), f[6], number(f[7]),
                        number(f[8])},
                 replace);
    else
        throw runtime_error("记录类别或字段数不正确");
}
School load(const string &file) {
    ifstream in(file);
    if (!in)
        throw runtime_error("无法读取 " + file);
    School d;
    string line;
    int n = 0;
    while (getline(in, line)) {
        ++n;
        if (n == 1 && line.substr(0, 3) == "\xEF\xBB\xBF")
            line.erase(0, 3);
        if (n == 1 && line == "Schedule/1")
            continue;
        if (n == 1)
            throw runtime_error("数据文件头错误");
        if (line.empty() || line[0] == '#')
            continue;
        try {
            put(d, line);
        } catch (const exception &e) {
            throw runtime_error("第" + to_string(n) + "行：" + e.what());
        }
    }
    if (!n || !in.eof())
        throw runtime_error("文件为空或读取中断");
    auto err = check(d, false);
    if (!err.empty())
        throw runtime_error(err);
    return d;
}
void save(const School &d) {
    fs::create_directories("data");
    ofstream out("data/current.tmp");
    out.exceptions(ios::badbit | ios::failbit);
    out << "Schedule/1\n";
    for (auto &[i, t] : d.teachers)
        out << "T|" << i << '|' << t << '\n';
    for (auto &[i, g] : d.groups)
        out << "G|" << i << '|' << g.name << '|' << g.size << '\n';
    for (auto &[i, r] : d.rooms)
        out << "R|" << i << '|' << r.name << '|' << r.capacity << '|' << r.type << '\n';
    for (auto &[i, s] : d.slots)
        out << "S|" << i << '|' << s.day << '|' << s.period << '\n';
    for (auto &[i, c] : d.courses)
        out << "C|" << i << '|' << c.name << '|' << c.teacher << '|' << c.group << '|' << c.count
            << '|' << c.type << '|' << c.room << '|' << c.slot << '\n';
    out.close();
    fs::rename("data/current.tmp", "data/current.txt");
}
string label(Slot s) {
    return "周" + vector<string>{"", "一", "二", "三", "四", "五", "六", "日"}.at(s.day) + "第" +
           to_string(s.period) + "节";
}
static string quote(string x) {
    string out = "\"";
    if (!x.empty() && string("=+-@").find(x.front()) != string::npos)
        out += "'";
    for (char c : x) {
        if (c == '"')
            out += '"';
        out += c;
    }
    return out + '"';
}
void show(const School &d, int mode, int key, bool csv) {
    ofstream out;
    if (csv) {
        auto err = check(d, true);
        if (!err.empty())
            throw runtime_error(err);
        out.open("schedule.csv");
        out.exceptions(ios::badbit | ios::failbit);
        out << "\xEF\xBB\xBF" << "时段,课程编号,课程,教师,班级,人数,教室,容量\n";
    }
    vector<tuple<int, int, int>> order;
    for (auto &[i, c] : d.courses) {
        if ((mode == 1 && c.teacher != key) || (mode == 2 && c.group != key) ||
            (mode == 3 && c.room != key) || (mode == 4 && c.slot != key) || (mode == 5 && c.slot))
            continue;
        Slot s = c.slot ? d.slots.at(c.slot) : Slot{8, 0};
        order.emplace_back(s.day, s.period, i);
    }
    if (order.empty())
        cout << "没有匹配记录。\n";
    for (auto [day, p, i] : order) {
        auto &c = d.courses.at(i);
        auto &t = d.teachers.at(c.teacher);
        auto &g = d.groups.at(c.group).name;
        string when = c.slot ? label({day, p}) : "待排";
        string where = c.room ? d.rooms.at(c.room).name : "—";
        if (csv)
            out << quote(when) << ',' << i << ',' << quote(c.name) << ',' << quote(t) << ','
                << quote(g) << ',' << c.count << ',' << quote(where) << ','
                << d.rooms.at(c.room).capacity << '\n';
        else
            cout << when << "  /  " << where << "  /  #" << i << " " << c.name << "  /  " << t
                 << "  /  " << g << "（" << c.count << "人）\n";
    }
    if (csv) {
        out.close();
        cout << "已导出 schedule.csv\n";
    }
}
