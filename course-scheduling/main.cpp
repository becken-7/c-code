// 高级语言程序设计综合实验 · 14 课程排课系统　成梓和　2026302192078
#include "Scheduler.h"
#include <filesystem>
#include <iostream>
#include <set>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif
using namespace std;
string ask(const string &prompt) {
    cout << prompt;
    string x;
    if (!getline(cin, x))
        throw runtime_error("输入结束");
    return x;
}
int readInt(const string &prompt, int high = 2147483647) {
    int i = number(ask(prompt));
    if (i > high)
        throw runtime_error("选项超出范围");
    return i;
}
void listAll(const School &d) {
    cout << "\n教师：";
    for (auto &[i, t] : d.teachers)
        cout << i << ' ' << t << "   ";
    cout << "\n班级：";
    for (auto &[i, g] : d.groups)
        cout << i << ' ' << g.name << '(' << g.size << ")   ";
    cout << "\n教室：";
    for (auto &[i, r] : d.rooms)
        cout << i << ' ' << r.name << '(' << r.capacity << ' ' << r.type << ")   ";
    cout << "\n时段：\n";
    int k = 0;
    for (auto &[i, s] : d.slots)
        cout << i << ' ' << label(s) << (++k % 4 ? "    " : "\n");
    cout << "\n课程 / 教师号 / 班级号 / 人数 / 要求 / 教室号 / 时段号（0 表示待排）\n";
    for (auto &[i, c] : d.courses)
        cout << i << ' ' << c.name << " / " << c.teacher << " / " << c.group << " / " << c.count
             << " / " << c.type << " / " << c.room << " / " << c.slot << '\n';
}
bool edit(School &d) {
    listAll(d);
    int op = readInt("1 新增  2 修改  3 删除  0 返回：", 3);
    if (!op)
        return false;
    int kind = readInt("1 教师  2 班级  3 教室  4 时段  5 课程  0 返回：", 5);
    if (!kind)
        return false;
    int id = readInt("记录编号（正整数）：");
    if (op == 3) {
        size_t n = 0;
        switch (kind) {
        case 1:
            n = d.teachers.erase(id);
            break;
        case 2:
            n = d.groups.erase(id);
            break;
        case 3:
            n = d.rooms.erase(id);
            break;
        case 4:
            n = d.slots.erase(id);
            break;
        case 5:
            n = d.courses.erase(id);
            break;
        }
        if (!n)
            throw runtime_error("编号不存在");
        return true;
    }
    vector<vector<string>> fields = {
        {},
        {"姓名"},
        {"班级名", "班级人数"},
        {"教室名", "容量", "类型（普通/实验等）"},
        {"星期（1~7）", "节次（1~12）"},
        {"课程名", "教师号", "班级号", "选课人数", "教室类型（可填不限）"}};
    string row = string(1, " TGRSC"[kind]) + "|" + to_string(id);
    for (auto &f : fields[kind]) {
        auto v = ask(f + "：");
        if (v.find('|') != string::npos)
            throw runtime_error("字段不能含竖线");
        row += "|" + v;
    }
    if (kind == 5) {
        if (op == 2 && d.courses.count(id)) {
            auto &c = d.courses.at(id);
            row += "|" + to_string(c.room) + "|" + to_string(c.slot);
        } else
            row += "|0|0";
    }
    put(d, row, op == 2);
    return true;
}
void manual(School &d) {
    listAll(d);
    int id = readInt("课程号：");
    if (!d.courses.count(id))
        throw runtime_error("课程不存在");
    auto &c = d.courses.at(id);
    c.room = readInt("教室号（0 撤销）：");
    c.slot = c.room ? readInt("时段号：") : 0;
}
void stats(const School &d) {
    size_t done = 0;
    set<int> slots;
    for (auto &[i, c] : d.courses)
        if (c.slot) {
            ++done;
            slots.insert(c.slot);
        }
    cout << "已排 " << done << " / " << d.courses.size() << " 门，待排 "
         << d.courses.size() - done << " 门；空闲时段 " << d.slots.size() - slots.size()
         << " 个。\n";
    auto total = d.rooms.size() * d.slots.size();
    if (total)
        cout << "教室时段占用率：" << 100.0 * done / total << "%\n";
}
void report(Result r) {
    cout << (r.solved    ? "有解，独立复核通过"
             : r.limited ? "达到节点上限，尚未找到解"
                         : "已穷尽搜索，无解")
         << "；节点 " << r.nodes << "，撤销 " << r.backs << '\n';
}
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    School d;
    try {
        if (filesystem::exists("data/current.txt"))
            d = load("data/current.txt");
        else
            cout << "未找到存档，从空表开始。可选 8 载入案例。\n";
    } catch (const exception &e) {
        cerr << "存档未改动，请修复后再运行：" << e.what() << '\n';
        return 1;
    }
    cout << "课程排课系统    ";
    stats(d);
    bool dirty = false;
    while (true) {
        try {
            cout << "\n1 资料维护   2 自动重排   3 查询课表   4 统计   5 保存\n6 独立检查   7 "
                    "导出 CSV   8 载入案例   9 手动调课   10 算法比较   0 退出\n";
            int op = readInt(dirty ? "有未保存修改 > " : "选择 > ", 10);
            if (op == 0) {
                if (dirty)
                    save(d);
                cout << "已退出。\n";
                return 0;
            }
            if (op == 1 || op == 9) {
                School trial = d;
                if (op == 1) {
                    if (!edit(trial))
                        continue;
                } else
                    manual(trial);
                auto err = check(trial, false);
                if (!err.empty())
                    throw runtime_error(err);
                d = move(trial);
                dirty = true;
                cout << "当前资料已通过检查。\n";
            }
            if (op == 2) {
                auto r = solve(d, true);
                report(r);
                if (r.solved)
                    dirty = true;
                else {
                    if (!r.limited)
                        cout << explainShortage(d);
                    cout << "保留原课表。\n";
                }
            }
            if (op == 3) {
                int m = readInt("0 全部  1 教师  2 班级  3 教室  4 时段  5 待排：", 5);
                show(d, m, m && m < 5 ? readInt("编号：") : 0);
            }
            if (op == 4)
                stats(d);
            if (op == 5) {
                save(d);
                dirty = false;
                cout << "已保存到 data/current.txt\n";
            }
            if (op == 6) {
                auto e = check(d, true);
                cout << (e.empty() ? "完整课表检查通过" : e) << '\n';
            }
            if (op == 7)
                show(d, 0, 0, true);
            if (op == 8) {
                int i = readInt("1 正常  2 无解  3 紧张  0 返回（替换内存，退出时保存）：", 3);
                if (!i)
                    continue;
                if (ask("确认替换？输入 y 继续：") != "y")
                    continue;
                d = load("cases/" + to_string(i) + ".txt");
                dirty = true;
                stats(d);
            }
            if (op == 10) {
                School copy = d;
                cout << "编号顺序：";
                report(solve(copy, false));
                cout << "动态 MRV：";
                report(solve(copy, true));
            }
        } catch (const exception &e) {
            if (!cin)
                return dirty ? 1 : 0;
            cout << "操作未完成：" << e.what() << '\n';
        }
    }
}

