#ifndef PROCESS_HPP
#define PROCESS_HPP

#include <string>
#include <vector>
#include <bitset>

struct Process {
    int pid;
    std::string name;
    size_t ramStart;
    size_t ramSize;
    long long cycleCount; // CPU cycles consumed
    
    // Saved Context (Simulated)
    std::bitset<8> savedPC;
    std::bitset<8> savedR0, savedR1, savedR2, savedR3;
    std::bitset<8> savedFLAGS;

    bool isActive;

    Process() : pid(-1), ramStart(0), ramSize(0), cycleCount(0), isActive(false) {}
};

#endif // PROCESS_HPP
