#pragma once
#include "Scheduler.hpp"
#include <queue>
#include <vector>
#include <functional>

struct PriorityCompare {
    bool operator()(const std::shared_ptr<PCB>& a, const std::shared_ptr<PCB>& b) const {
        if (a->priority != b->priority) return a->priority > b->priority; // lower priority number = higher priority
        if (a->arrivalTime != b->arrivalTime) return a->arrivalTime < b->arrivalTime;
        return a->pid < b->pid;
    }
};

class PriorityScheduler : public Scheduler {
    std::priority_queue<std::shared_ptr<PCB>, std::vector<std::shared_ptr<PCB>>, PriorityCompare> pq;
public:
    void add_process(std::shared_ptr<PCB> p) override { pq.push(p); }
    std::shared_ptr<PCB> pick_next() override {
        if (pq.empty()) return nullptr;
        auto p = pq.top();
        pq.pop();
        return p;
    }
    std::shared_ptr<PCB> peek() const override {
        if (pq.empty()) return nullptr;
        return pq.top();
    }
    void requeue(std::shared_ptr<PCB> p) override { if(p) pq.push(p); }
    bool empty() const override { return pq.empty(); }
    bool is_preemptive() const override { return true; }
};
