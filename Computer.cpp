#include "Computer.hpp"
#include <iostream>
#include <thread>
#include <chrono>

Computer::Computer() : isOn(false), totalCycles(0), nextPID(1), currentPID(-1) {
    cpu.connectToMotherboard(&motherboard);
}

void Computer::powerOn() {
    isOn = true;
    cpu.reset();
    std::cout << "System Booted. checking 'bmo_fs'...\n";
    // UserManager auto-loads from file now.
    // FS is real-time.
}

void Computer::shutdown() {
    isOn = false;
    // UserManager auto-saves on change.
    std::cout << "System Shut Down.\n";
}

void Computer::loadProgram(const std::string& name) {
    auto prog = motherboard.storage.loadProgram(name);
    if (!prog.empty()) {
        motherboard.ram.loadProgram(prog, 0); 
        std::cout << "Loaded program '" << name << "' into RAM." << std::endl;
    } else {
        std::cout << "Program not found.\n";
    }
}

void Computer::exec(const std::string& path) {
    std::string user = userManager.getCurrentUser();
    std::vector<uint8_t> binary = motherboard.storage.readBinaryFile(path, user);
    
    if (binary.empty()) {
        std::cout << "Error: Could not read executable '" << path << "'\n";
        return;
    }
    
    // Simple Monotasking OS: Clear RAM and Load at 0
    // Real OS would look for a free hole in RAM.
    std::cout << "OS: Allocating Memory for PID " << nextPID << " (" << binary.size() << " bytes)...\n";
    
    if (binary.size() > motherboard.ram.getSize()) {
        std::cout << "Error: Program too large for RAM.\n";
        return;
    }

    // Convert uint8_t to bitset<8>
    std::vector<std::bitset<8>> prog;
    for(auto b : binary) {
        prog.push_back(std::bitset<8>(b));
    }
    
    motherboard.ram.loadProgram(prog, 0); // Loads at 0 and clears rest if we modified loadProgram, but currently it overwrites.
    // Ideally we should clear RAM first for security/cleanliness.
    for(size_t i=0; i<motherboard.ram.getSize(); ++i) motherboard.ram.write(i, 0);
    motherboard.ram.loadProgram(prog, 0);

    // Create PCB
    Process p;
    p.pid = nextPID++;
    p.name = path;
    p.ramStart = 0;
    p.ramSize = binary.size();
    p.cycleCount = 0;
    p.isActive = true;
    
    processTable[p.pid] = p;
    currentPID = p.pid;
    
    cpu.reset(); // PC = 0, Registers = 0
    std::cout << "Process " << p.pid << " created (" << p.name << "). Ready to run.\n";
}

void Computer::ps() const {
    std::cout << "PID\tNAME\t\tMEM\tCYCLES\tSTATE\n";
    std::cout << "---\t----\t\t---\t------\t-----\n";
    for(const auto& pair : processTable) {
        const auto& p = pair.second;
        std::string state = (currentPID == p.pid) ? "RUNNING" : "WAITING"; // or TERMINATED
        std::cout << p.pid << "\t" << p.name << "\t" << p.ramSize << "B\t" << p.cycleCount << "\t" << state << "\n";
    }
}

void Computer::runCycle() {
    if (!isOn || cpu.isHalted()) return;
    cpu.step();
    totalCycles++;
    if (currentPID != -1) {
        processTable[currentPID].cycleCount++;
    }
}

void Computer::run() {
    std::cout << "Starting execution..." << std::endl;
    auto start = std::chrono::high_resolution_clock::now();

    while (isOn && !cpu.isHalted()) {
        runCycle();
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

    std::cout << "Execution Halted." << std::endl;
    std::cout << "Session Cycles: " << totalCycles << ", Time: " << duration << "ms" << std::endl;
}

void Computer::printSystemStats() const {
    std::cout << "=== BMO SYSTEM STATUS ===\n";
    std::cout << "[CPU] Clock Cycles: " << totalCycles << "\n";
    // Simulated Usage: Random or based on recent activity? 
    // Let's just say "100%" when running, "0%" when idle.
    std::cout << "[CPU] Load: " << (isOn && !cpu.isHalted() ? "100%" : "0% (Idle)") << "\n";
    
    // RAM
    size_t ramSize = motherboard.ram.getSize();
    // Count non-zero bytes for usage
    int usedBytes = 0;
    for(size_t i=0; i<ramSize; ++i) {
        if (motherboard.ram.read(std::bitset<8>(i)).any()) usedBytes++;
    }
    double ramUsage = (double)usedBytes / ramSize * 100.0;
    std::cout << "[RAM] Usage: " << usedBytes << "/" << ramSize << " Bytes (" << ramUsage << "%)\n";
    
    std::cout << "[DSK] Mode: Real-Time Host Mapping (bmo_fs)\n";
    std::cout << "[USR] Active: " << userManager.getCurrentUser() << "\n";
    std::cout << "=========================\n";
}
