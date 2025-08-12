#pragma once
#include <memory>
#include <vector>
#include <string>
#include "Scheduler.hpp"
#include "PCB.hpp"

class Simulator {
public:
    Simulator(std::shared_ptr<Scheduler> scheduler, int quantum, int memorySize);

    void load_processes(const std::vector<std::shared_ptr<PCB>>& procs);
    bool is_finished() const;
    void tick();
    void print_state_ncurses() const;
    void print_summary_ncurses() const;

private:
    std::shared_ptr<Scheduler> scheduler;
    int quantum;
    int memorySize;
    int timeSliceRemaining = 0;
    int totalCpuTimeUsed = 0;
    int currentTime = 0;
    std::vector<std::shared_ptr<PCB>> allProcesses;
    std::vector<std::shared_ptr<PCB>> readyQueue;
    std::vector<std::shared_ptr<PCB>> blockedQueue;
    std::vector<std::shared_ptr<PCB>> completed;
    std::shared_ptr<PCB> runningProcess;

    std::string ready_queue_string() const;
    std::string blocked_queue_string() const;
    std::string completed_processes_string() const;
    std::string memory_bar() const;
};
