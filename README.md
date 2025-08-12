# Tinkeros - CPU Scheduling Simulator

Tinkeros is a CPU scheduling simulator written in C++.  
It supports multiple scheduling algorithms (Round Robin, FCFS, SJF, Priority) with memory management and I/O simulation.

## Features
- Multiple scheduling algorithms
- I/O blocking simulation
- Memory allocation visualization
- ncurses-based UI for real-time simulation display
- Summary statistics (turnaround, waiting time, CPU utilization)

## Build and Run

```bash
mkdir build
cd build
cmake ..
make
./tinkeros [scheduler]
````

### scheduler options:
* rr   - Round Robin
* fcfs - First Come First Serve
* sjf  - Shortest Job First
* pri  - Priority Scheduling


## Controls during simulation
* `q` - Quit
* `p` - Pause/Resume
* `s` - Step (when paused)

