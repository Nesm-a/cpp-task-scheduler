#include <algorithm>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

struct Task { std::string name; int priority; int duration; };

// Higher priority first; for equal priority, shorter job first.
struct Cmp {
    bool operator()(const Task &a, const Task &b) const {
        if (a.priority != b.priority) return a.priority < b.priority;
        return a.duration > b.duration;
    }
};

struct Run { std::string name; int start, end; };

std::vector<Run> schedule(const std::vector<Task> &tasks) {
    std::priority_queue<Task, std::vector<Task>, Cmp> pq(tasks.begin(), tasks.end());
    std::vector<Run> out;
    int t = 0;
    while (!pq.empty()) {
        Task k = pq.top(); pq.pop();
        out.push_back({k.name, t, t + k.duration});
        t += k.duration;
    }
    return out;
}

double average_wait(const std::vector<Run> &runs) {
    if (runs.empty()) return 0;
    double s = 0;
    for (auto &r : runs) s += r.start;
    return s / runs.size();
}

#ifndef TESTING
int main() {
    std::vector<Task> tasks = {{"email", 1, 5}, {"deploy", 3, 20}, {"fix bug", 3, 10}, {"lunch", 2, 30}};
    for (auto &r : schedule(tasks)) std::cout << r.name << " " << r.start << "-" << r.end << "\n";
    std::cout << "average wait: " << average_wait(schedule(tasks)) << "\n";
}
#else
#include <cassert>
int main() {
    auto r = schedule({{"a", 1, 5}, {"b", 3, 20}, {"c", 3, 10}, {"d", 2, 30}});
    assert(r.size() == 4);
    assert(r[0].name == "c" && r[1].name == "b" && r[2].name == "d" && r[3].name == "a");
    assert(r[1].start == 10 && r[3].end == 65);
    assert(average_wait({}) == 0);
    std::cout << "ok\n";
}
#endif
