#pragma once
#include "Scheduler.hpp"
#include <set>
#include <memory>

struct SJFCompare {
    bool operator()(const std::shared_ptr<PCB>& a, const std::shared_ptr<PCB>& b) const {
        if (a->burstTime != b->burstTime) return a->burstTime < b->burstTime;
        if (a->arrivalTime != b->arrivalTime) return a->arrivalTime < b->arrivalTime;
        return a->pid < b->pid;
    }
};

class SJFScheduler : public Scheduler {
    std::multiset<std::shared_ptr<PCB>, SJFCompare> ready;
public:
    void add_process(std::shared_ptr<PCB> p) override { ready.insert(p); }
    std::shared_ptr<PCB> pick_next() override {
        if (ready.empty()) return nullptr;
        auto it = ready.begin();
        auto p = *it;
        ready.erase(it);
        return p;
    }
    std::shared_ptr<PCB> peek() const override {
        if (ready.empty()) return nullptr;
        return *ready.begin();
    }
    void requeue(std::shared_ptr<PCB> p) override {
        if (p) ready.insert(p);
    }
    bool empty() const override { return ready.empty(); }
    bool is_preemptive() const override { return true; }
};
