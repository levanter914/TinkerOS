#include "Simulator.hpp"
#include "RRScheduler.hpp" // for dynamic_cast
#include <ncurses.h>
#include <sstream>
#include <iostream>
#include <cstdio>
#include <ncurses.h>
#include <iomanip>
#include <string>
#include <vector>
#include <chrono>
#include <thread>

Simulator::Simulator(std::shared_ptr<Scheduler> scheduler, int quantum, int memorySize)
    : scheduler(std::move(scheduler)), quantum(quantum), memorySize(memorySize), currentTime(0), timeSliceRemaining(0) {}

void Simulator::load_processes(const std::vector<std::shared_ptr<PCB>> &procs)
{
    allProcesses = procs;
}

bool Simulator::is_finished() const
{
    return completed.size() == allProcesses.size();
}

void Simulator::tick()
{

    // Unblock processes whose IO finished
    for (auto it = blockedQueue.begin(); it != blockedQueue.end();)
    {
        (*it)->ioRemaining--;
        if ((*it)->ioRemaining <= 0)
        {
            (*it)->blocked = false;
            readyQueue.push_back(*it);
            std::cout << "[DEBUG] Process PID=" << (*it)->pid << " finished I/O at time " << currentTime << "\n";
            it = blockedQueue.erase(it);
        }
        else
        {
            ++it;
        }
    }

    // 1. Admit new processes
    for (auto &p : allProcesses)
    {
        if (p->arrivalTime == currentTime)
        {
            readyQueue.push_back(p);
            scheduler->add_process(p);
            std::cout << "[DEBUG] Process PID=" << p->pid << " arrived at time " << currentTime << "\n";
        }
    }

    // 2. Pick next if none running
    if (!runningProcess && !scheduler->empty())
    {
        runningProcess = scheduler->pick_next();
        timeSliceRemaining = quantum;
        if (runningProcess && runningProcess->startTime == -1)
        {
            runningProcess->startTime = currentTime;
        }
    }

    // 3. Run the process
    if (runningProcess)
    {
        runningProcess->burstTime--;
        timeSliceRemaining--;
        totalCpuTimeUsed++;

        // IO handling
        if (runningProcess->ioTriggerRemaining > 0)
        {
            runningProcess->ioTriggerRemaining--;
            if (runningProcess->ioTriggerRemaining == 0)
            {
                runningProcess->ioRemaining = runningProcess->ioDuration;
                runningProcess->blocked = true; 
                blockedQueue.push_back(runningProcess);
                std::cout << "[DEBUG] Process PID=" << runningProcess->pid << " started I/O at time " << currentTime << "\n";
                runningProcess.reset();
                timeSliceRemaining = quantum;
            }
        }

        if (runningProcess && runningProcess->burstTime <= 0)
        {
            runningProcess->finishTime = currentTime + 1;
            completed.push_back(runningProcess);
            runningProcess.reset();
        }
        else if (runningProcess)
        {
            // RR quantum expiration
            if (timeSliceRemaining <= 0 && dynamic_cast<RRScheduler *>(scheduler.get()) != nullptr)
            {
                std::cout << "[DEBUG] Quantum expired for PID " << runningProcess->pid << " at time " << currentTime << "\n";
                scheduler->requeue(runningProcess);
                runningProcess.reset();
            }
            // Preemptive check for other schedulers
            else if (scheduler->is_preemptive() && !scheduler->empty())
            {
                auto top = scheduler->peek();
                if (top && top != runningProcess && top->burstTime < runningProcess->burstTime)
                {
                    scheduler->requeue(runningProcess);
                    runningProcess = scheduler->pick_next();
                    if (runningProcess && runningProcess->startTime == -1)
                    {
                        runningProcess->startTime = currentTime;
                    }
                }
            }
        }
    }

    currentTime++;
}

void Simulator::print_state_ncurses() const {
    clear();

    mvprintw(0, 0, "=== Tinkeros Process Scheduler Simulation ===");
    mvprintw(2, 0, "Time: %d", currentTime);

    if (runningProcess) {
        attron(A_BOLD | COLOR_PAIR(1));
        mvprintw(4, 0, "Running Process: PID=%d (rem=%d)", runningProcess->pid, runningProcess->burstTime);
        attroff(A_BOLD | COLOR_PAIR(1));
    } else {
        mvprintw(4, 0, "Running Process: idle");
    }

    mvprintw(6, 0, "Ready Queue: %s", ready_queue_string().c_str());
    mvprintw(8, 0, "Blocked Queue: %s", blocked_queue_string().c_str());
    mvprintw(10, 0, "Completed: %s", completed_processes_string().c_str());
    mvprintw(12, 0, "[Memory] %s", memory_bar().c_str());

    mvprintw(14, 0, "Controls: p - pause/resume, s - step, q - quit");

    refresh();
}


void Simulator::print_summary_ncurses() const
{
    if (completed.empty()) {
        clear();
        printw("No processes completed.\n");
        refresh();
        return;
    }

    clear();

    attron(A_BOLD | A_UNDERLINE);
    printw("=== Simulation Summary ===\n\n");
    attroff(A_BOLD | A_UNDERLINE);

    // Print table header with colors and bold
    attron(A_BOLD);
    printw("%-5s %-7s %-7s %-7s %-11s %-8s\n",
           "PID", "Arrival", "Start", "Finish", "Turnaround", "Waiting");
    attroff(A_BOLD);

    double totalTurnaround = 0.0;
    double totalWaiting = 0.0;

    for (const auto& p : completed) {
        int turnaround = p->finishTime - p->arrivalTime;
        int waiting = turnaround - p->burstTime;

        totalTurnaround += turnaround;
        totalWaiting += waiting;

        printw("%-5d %-7d %-7d %-7d %-11d %-8d\n",
               p->pid, p->arrivalTime, p->startTime, p->finishTime, turnaround, waiting);
    }

    int n = static_cast<int>(completed.size());
    double avgTurnaround = totalTurnaround / n;
    double avgWaiting = totalWaiting / n;
    double cpuUtil = (static_cast<double>(totalCpuTimeUsed) / currentTime) * 100.0;

    printw("\nAverage turnaround time: %.2f\n", avgTurnaround);
    printw("Average waiting time:    %.2f\n", avgWaiting);
    printw("CPU Utilization:         %.2f%%\n", cpuUtil);

    printw("\nExiting in 5 seconds...\n");
    refresh();

    // Wait 5 seconds before exit
    std::this_thread::sleep_for(std::chrono::seconds(5));
}


std::string Simulator::ready_queue_string() const
{
    if (readyQueue.empty())
        return "empty";
    std::ostringstream oss;
    for (auto &p : readyQueue)
    {
        oss << "PID=" << p->pid << "(rem=" << p->burstTime << ") ";
    }
    return oss.str();
}

std::string Simulator::blocked_queue_string() const
{
    if (blockedQueue.empty())
        return "none";
    std::ostringstream oss;
    for (auto &p : blockedQueue)
    {
        oss << "PID=" << p->pid << "(io=" << p->ioRemaining << ") ";
    }
    return oss.str();
}

std::string Simulator::completed_processes_string() const
{
    if (completed.empty())
        return "none";
    std::ostringstream oss;
    for (auto &p : completed)
    {
        oss << "PID=" << p->pid << " ";
    }
    return oss.str();
}

std::string Simulator::memory_bar() const
{
    int used = 0;
    if (runningProcess)
        used += runningProcess->memory;
    for (auto &p : readyQueue)
        used += p->memory;
    for (auto &p : blockedQueue)
        used += p->memory;
    int totalSlots = 40;
    int usedSlots = (used * totalSlots) / memorySize;

    std::string bar;
    bar.append(usedSlots, '#');
    bar.append(totalSlots - usedSlots, '.');
    char buf[32];
    snprintf(buf, sizeof(buf), " (%d/%d)", used, memorySize);
    bar += buf;
    return bar;
}