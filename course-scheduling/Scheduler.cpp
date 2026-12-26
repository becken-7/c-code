// 高级语言程序设计综合实验 · 14 课程排课系统　成梓和　2026302192078
#include "Scheduler.h"
#include <set>
#include <stdexcept>
#include <tuple>
using namespace std;

// 验收时不调用搜索中的候选判断。按实际星期和节次登记三类资源。
string check(const School &d, bool complete) {
    set<string> teachers, groups, rooms;
    set<pair<int, int>> times;
    set<pair<string, int>> names;
    set<tuple<int, int, int>> teaching, studying, occupied;
    for (auto &[id, n] : d.teachers)
        if (!teachers.insert(n).second)
            return "教师重名，请加后缀区分";
    for (auto &[id, g] : d.groups)
        if (!groups.insert(g.name).second || g.size <= 0)
            return "班级重复或人数不合法";
    for (auto &[id, r] : d.rooms)
        if (!rooms.insert(r.name).second || r.capacity <= 0 || r.type == "不限")
            return "教室重复、容量或类型不合法";
    for (auto &[id, s] : d.slots)
        if (s.day < 1 || s.day > 7 || s.period < 1 || s.period > 12 ||
            !times.emplace(s.day, s.period).second)
            return "时段重复或越界";
    if (d.courses.size() > 50)
        return "小型系统最多录入50门课";
    if (complete && d.courses.empty())
        return "没有课程";
    for (auto &[id, c] : d.courses) {
        string msg = "课程" + to_string(id) + "（" + c.name + "）：";
        if (!names.emplace(c.name, c.group).second)
            return msg + "同班课程重复";
        if (!d.teachers.count(c.teacher) || !d.groups.count(c.group))
            return msg + "教师或班级不存在，检查关联记录";
        if (c.count <= 0 || c.count > d.groups.at(c.group).size)
            return msg + "选课人数不合法";
        if (!c.room && !c.slot) {
            if (complete)
                return msg + "尚未安排";
            continue;
        }
        if (!d.rooms.count(c.room) || !d.slots.count(c.slot))
            return msg + "教室或时段不存在，检查关联记录";
        auto &r = d.rooms.at(c.room);
        auto s = d.slots.at(c.slot);
        if (r.capacity < c.count)
            return msg + "容量不足";
        if (c.type != "不限" && c.type != r.type)
            return msg + "教室类型不符";
        if (!teaching.emplace(s.day, s.period, c.teacher).second)
            return msg + "教师冲突";
        if (!studying.emplace(s.day, s.period, c.group).second)
            return msg + "班级冲突";
        if (!occupied.emplace(s.day, s.period, c.room).second)
            return msg + "教室冲突";
    }
    return {};
}

using Choices = vector<pair<int, int>>;
static Choices available(const School &d, const Course &c) {
    Choices opts;
    for (auto &[s, time] : d.slots) {
        set<int> used;
        bool busy = false;
        for (auto &[id, x] : d.courses)
            if (x.slot == s) {
                if (x.teacher == c.teacher || x.group == c.group) {
                    busy = true;
                    break;
                }
                used.insert(x.room);
            }
        if (busy)
            continue;
        for (auto &[r, room] : d.rooms)
            if (!used.count(r) && room.capacity >= c.count &&
                (c.type == "不限" || room.type == c.type))
                opts.emplace_back(r, s);
    }
    return opts;
}

static bool searchPlan(School &d, bool mrv, int limit, Result &result) {
    if (result.nodes >= limit) {
        result.limited = true;
        return false;
    }
    ++result.nodes;
    Course *next = nullptr;
    Choices best;
    // 每深入一层，已占用的资源都会变化，不能沿用上一层的候选数。
    for (auto &[id, c] : d.courses) {
        if (c.slot)
            continue;
        auto opts = available(d, c);
        if (opts.empty())
            return false;
        if (!next || opts.size() < best.size()) {
            next = &c;
            best = move(opts);
        }
        if (!mrv)
            break;
    }
    if (!next)
        return true;
    for (auto [room, slot] : best) {
        next->room = room;
        next->slot = slot;
        if (searchPlan(d, mrv, limit, result))
            return true;
        next->room = next->slot = 0;
        ++result.backs;
        if (result.limited)
            break;
    }
    return false;
}
Result solve(School &d, bool mrv, int limit) {
    auto err = check(d, false);
    if (!err.empty())
        throw runtime_error(err);
    if (d.courses.empty() || d.rooms.empty() || d.slots.empty())
        throw runtime_error("请先录入课程、教室和时段");
    School trial = d; // 在副本上重排，失败时原有手动安排仍可用
    for (auto &[id, c] : trial.courses)
        c.room = c.slot = 0;
    Result result;
    result.solved = searchPlan(trial, mrv, limit, result);
    if (result.solved) {
        err = check(trial, true);
        if (!err.empty())
            throw runtime_error("复核失败：" + err);
        d = move(trial);
    }
    return result;
}

// 只在搜索耗尽后解释可直接证明的缺口，不用这些统计代替搜索。
string explainShortage(const School &d) {
    const auto slots = d.slots.size();
    const auto seats = slots * d.rooms.size();
    map<int, size_t> byGroup, byTeacher;
    string reason;
    if (d.courses.size() > seats)
        reason += "教室时段不足：" + to_string(d.courses.size()) + " 门课只有 " +
                  to_string(seats) + " 个位置。\n";
    for (const auto &[id, c] : d.courses) {
        ++byGroup[c.group];
        ++byTeacher[c.teacher];
        bool fits = false;
        for (const auto &[key, r] : d.rooms) {
            if (r.capacity >= c.count && (c.type == "不限" || c.type == r.type)) {
                fits = true;
                break;
            }
        }
        if (!fits)
            reason += c.name + "：没有同时满足容量和类型的教室。\n";
    }
    auto checkLoad = [&](const string &who, size_t n) {
        if (n > slots)
            reason += who + " 需要 " + to_string(n) + " 个时段，只有 " + to_string(slots) + " 个。\n";
    };
    for (auto [id, n] : byGroup)
        checkLoad(d.groups.at(id).name, n);
    for (auto [id, n] : byTeacher)
        checkLoad(d.teachers.at(id), n);
    return reason.empty() ? "未发现简单的数量缺口，请检查多门课程对同类教室的竞争。\n" : reason;
}
