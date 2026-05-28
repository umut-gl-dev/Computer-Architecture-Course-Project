#include "GPU.hpp"
#include <iostream>

GPU::GPU() {
    clear();
}

void GPU::writeChar(char c) {
    // Simple console output simulation
    std::cout << c;
}

void GPU::writeInt(int val) {
    std::cout << val << std::endl;
}

void GPU::clear() {
    buffer.clear();
    // In a real terminal, we might emit functionality to clear screen, but here we just reset state
}

void GPU::render() const {
    // For this simple BMO, output happens immediately on OUT instruction, 
    // but we could buffer it here if we wanted a "screen refresh" mechanic.
}
