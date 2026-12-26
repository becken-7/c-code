// 高级语言程序设计综合实验 · 14 课程排课系统　成梓和　2026302192078
#pragma once
#include <map>
#include <string>
#include <vector>

struct Group {
    std::string name;
    int size;
};
struct Room {
    std::string name;
    int capacity;
    std::string type;
};
struct Slot {
    int day, period;
};
struct Course {
    std::string name;
    int teacher, group, count;
    std::string type;
    int room = 0, slot = 0; // 两个编号同时为零表示未排
};
struct School {
    std::map<int, std::string> teachers;
    std::map<int, Group> groups;
    std::map<int, Room> rooms;
    std::map<int, Slot> slots;
    std::map<int, Course> courses;
};
struct Result {
    int nodes = 0, backs = 0;
    bool solved = false, limited = false;
};
std::string check(const School &d, bool complete);
Result solve(School &d, bool mrv, int limit = 200000);
int number(const std::string &text);
void put(School &d, const std::string &line, bool replace = false);
School load(const std::string &file);
void save(const School &d);
std::string label(Slot s);
void show(const School &d, int mode, int key, bool csv = false);

std::string explainShortage(const School &d);
