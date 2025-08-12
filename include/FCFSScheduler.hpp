#pragma once
#include "Scheduler.hpp"
#include <queue>

class FCFSScheduler : public Scheduler {
    std::queue<std::shared_ptr<PCB>> q;
public:
    void add_process(std::shared_ptr<PCB> p) override { q.push(p); }
    std::shared_ptr<PCB> pick_next() override {
        if (q.empty()) return nullptr;
        auto p = q.front(); q.pop();
        return p;
    }
    std::shared_ptr<PCB> peek() const override {
        if (q.empty()) return nullptr;
        return q.front();
    }
    void requeue(std::shared_ptr<PCB> p) override { if(p) q.push(p); }
    bool empty() const override { return q.empty(); }
    bool is_preemptive() const override { return false; }
};
