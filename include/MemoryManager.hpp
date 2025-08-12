#pragma once
#include <vector>
#include <optional>

struct MemorySegment {
    int start;
    int size;
    int pid; // -1 -> free
};

class MemoryManager {
    int totalSize;
    std::vector<MemorySegment> segments;
public:
    explicit MemoryManager(int size);
    // returns start address if allocated
    std::optional<int> allocate(int pid, int size);
    void free(int pid);
    void printBar(int width=40) const;
    int used() const;
    int total() const { return totalSize; }
};
