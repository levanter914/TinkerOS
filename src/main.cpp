#include "Simulator.hpp"
#include "RRScheduler.hpp"
#include "FCFSScheduler.hpp"
#include "SJFScheduler.hpp"
#include "PriorityScheduler.hpp"
#include "PCB.hpp"
#include <memory>
#include <vector>
#include <ncurses.h>
#include <string>
#include <iostream>

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        std::cerr << "Usage: tinkeros <scheduler_type> (pri, sjf, fcfs, rr)\n";
        return 1;
    }

    std::string schedType = argv[1];
    std::shared_ptr<Scheduler> scheduler;

    if (schedType == "rr")
    {
        scheduler = std::make_shared<RRScheduler>(3);
    }
    else if (schedType == "fcfs")
    {
        scheduler = std::make_shared<FCFSScheduler>();
    }
    else if (schedType == "sjf")
    {
        scheduler = std::make_shared<SJFScheduler>();
    }
    else if (schedType == "pri")
    {
        scheduler = std::make_shared<PriorityScheduler>();
    }
    else
    {
        std::cerr << "Unknown scheduler type: " << schedType << "\n";
        return 1;
    }

    // Processes, Simulator setup same as before
    std::vector<std::shared_ptr<PCB>> processes = {
        std::make_shared<PCB>(1, 0, 5, 10),
        std::make_shared<PCB>(2, 2, 3, 15),
        std::make_shared<PCB>(3, 4, 7, 10),
        std::make_shared<PCB>(4, 6, 2, 20)};

    Simulator sim(scheduler, 3, 100);
    sim.load_processes(processes);

    // Initialize ncurses
    initscr();
    cbreak();
    noecho();
    timeout(200);
    start_color();
    init_pair(1, COLOR_GREEN, COLOR_BLACK); // for running process
    bool paused = false;
    while (!sim.is_finished())
    {
        int ch = getch();

        if (ch == 'q')
            break;
        else if (ch == 'p')
            paused = !paused;
        else if (ch == 's' && paused)
            sim.tick();

        if (!paused)
            sim.tick();

        sim.print_state_ncurses();
    }

    sim.print_summary_ncurses();

    endwin();

    return 0;
}
