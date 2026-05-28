#ifndef COMPUTER_HPP
#define COMPUTER_HPP

#include "Motherboard.hpp"
#include "CPU.hpp"
#include "UserManager.hpp"
#include "Process.hpp"
#include <string>
#include <vector>
#include <map>

class Computer {
private:
    Motherboard motherboard;
    CPU cpu;
    bool isOn;
    
    long totalCycles;

    // Process Management
    std::map<int, Process> processTable;
    int nextPID;
    int currentPID; // -1 if idle/OS

public:
    UserManager userManager;
    
    Computer();
    void powerOn();
    void shutdown(); // Persist data
    void loadProgram(const std::string& name); // Legacy
    void exec(const std::string& path); // New .exe loader
    void ps() const; // Process Status
    void runCycle();
    void run(); 
    const CPU& getCPU() const { return cpu; }
    Motherboard& getMB() { return motherboard; } // Allow mutable access for storage ops
    
    void printSystemStats() const;
};

#endif // COMPUTER_HPP
