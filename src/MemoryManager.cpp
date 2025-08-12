#include "MemoryManager.hpp"
#include <iostream>
#include <algorithm>

MemoryManager::MemoryManager(int size): totalSize(size) {
    segments.push_back({0, size, -1});
}

std::optional<int> MemoryManager::allocate(int pid, int size) {
    for (size_t i = 0; i < segments.size(); ++i) {
        auto &seg = segments[i];
        if (seg.pid == -1 && seg.size >= size) {
            int addr = seg.start;
            if (seg.size == size) {
                seg.pid = pid;
            } else {
                // shrink current free seg and insert allocated seg before it
                seg.start += size;
                seg.size -= size;
                segments.insert(segments.begin() + i, {addr, size, pid});
            }
            return addr;
        }
    }
    return std::nullopt;
}

void MemoryManager::free(int pid) {
    for (auto &seg : segments) {
        if (seg.pid == pid) seg.pid = -1;
    }
    // coalesce adjacent free segments
    std::vector<MemorySegment> out;
    for (auto &seg : segments) {
        if (!out.empty() && out.back().pid == -1 && seg.pid == -1) {
            out.back().size += seg.size;
        } else {
            out.push_back(seg);
        }
    }
    segments.swap(out);
}

int MemoryManager::used() const {
    int u = 0;
    for (auto &s : segments) if (s.pid != -1) u += s.size;
    return u;
}

void MemoryManager::printBar(int width) const {
    double frac = double(used()) / double(totalSize);
    int usedWidth = int(frac * width + 0.5);
    std::cout << "[Memory] ";
    for (int i = 0; i < usedWidth; ++i) std::cout << '#';
    for (int i = usedWidth; i < width; ++i) std::cout << '.';
    std::cout << " (" << used() << "/" << totalSize << ")\n";
}
