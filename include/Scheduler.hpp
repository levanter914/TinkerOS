#pragma once
#include <memory>
#include <vector>
#include "PCB.hpp"

class Scheduler {
public:
    virtual ~Scheduler() = default;

    virtual void add_process(std::shared_ptr<PCB> p) = 0;
    virtual std::shared_ptr<PCB> pick_next() = 0;
    virtual std::shared_ptr<PCB> peek() const = 0;
    virtual void requeue(std::shared_ptr<PCB> p) = 0;
    virtual bool empty() const = 0;
    virtual bool is_preemptive() const = 0;
};
