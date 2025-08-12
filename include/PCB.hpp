#pragma once
#include <vector>

struct PCB {
    int pid;
    int arrivalTime;      // absolute tick when process arrives
    int burstTime;        // CPU time left
    int memory;           // memory units
    int priority = 0;

    // IO trigger
    int ioTriggerRemaining = -1;
    int ioDuration = 0;
    int ioRemaining = 0;

    bool blocked = false;
    int startTime = -1;
    int finishTime = -1;

    PCB(int _pid=0, int _arrival=0, int _burst=0, int _mem=0)
        : pid(_pid),
          arrivalTime(_arrival),
          burstTime(_burst),
          memory(_mem) {}
};
