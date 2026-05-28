#ifndef CPU_HPP
#define CPU_HPP

#include <bitset>
#include <vector>
#include <string>

class Motherboard; // Forward declaration

class CPU {
private:
    std::bitset<8> R0, R1, R2, R3; // General Purpose Registers
    std::bitset<8> PC;             // Program Counter
    std::bitset<8> IR;             // Instruction Register
    std::bitset<8> FLAGS;          // Flags: [0: Zero, 1: Overflow/Carry, ... ]

    Motherboard* bus;              // Connection to the rest of the system
    bool halted;
    
    // Helper bitwise ALU operations
    std::bitset<8> aluAdd(std::bitset<8> a, std::bitset<8> b);
    std::bitset<8> aluSub(std::bitset<8> a, std::bitset<8> b);
    std::bitset<8> aluAnd(std::bitset<8> a, std::bitset<8> b);
    std::bitset<8> aluOr(std::bitset<8> a, std::bitset<8> b);
    std::bitset<8> aluXor(std::bitset<8> a, std::bitset<8> b);
    std::bitset<8> aluNot(std::bitset<8> a);
    
    void setZeroFlag(const std::bitset<8>& result);

    // Helpers to access registers by index
    std::bitset<8>& getRegister(int index);

public:
    CPU();
    void connectToMotherboard(Motherboard* mb);
    void reset();
    void step();   // Execute one Fetch-Decode-Execute cycle
    bool isHalted() const;
    
    // Performance/Debug info
    std::string getStateString() const;
};

#endif // CPU_HPP
