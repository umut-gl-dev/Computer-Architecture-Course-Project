#include "RAM.hpp"
#include <iomanip>

RAM::RAM(size_t sizeBytes) : size(sizeBytes) {
    memory.resize(size, std::bitset<8>(0));
}

void RAM::write(const std::bitset<8>& address, const std::bitset<8>& data) {
    unsigned long addr = address.to_ulong();
    if (addr < size) {
        memory[addr] = data;
    } else {
        std::cerr << "Error: Memory write out of bounds: " << addr << std::endl;
    }
}

std::bitset<8> RAM::read(const std::bitset<8>& address) const {
    unsigned long addr = address.to_ulong();
    if (addr < size) {
        return memory[addr];
    }
    std::cerr << "Error: Memory read out of bounds: " << addr << std::endl;
    return std::bitset<8>(0);
}

void RAM::loadProgram(const std::vector<std::bitset<8>>& program, int startAddress) {
    for (size_t i = 0; i < program.size(); ++i) {
        if (startAddress + i < size) {
            memory[startAddress + i] = program[i];
        }
    }
}

size_t RAM::getSize() const {
    return size;
}

void RAM::dump(int start, int length) const {
    std::cout << "RAM Dump (" << start << "-" << (start + length - 1) << "):" << std::endl;
    for (int i = start; i < start + length && i < (int)size; ++i) {
        std::cout << "[" << i << "]: " << memory[i] << " (" << memory[i].to_ulong() << ")" << std::endl;
    }
}
