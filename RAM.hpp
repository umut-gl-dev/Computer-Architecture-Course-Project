#ifndef RAM_HPP
#define RAM_HPP

#include <vector>
#include <bitset>
#include <iostream>

class RAM {
private:
    std::vector<std::bitset<8>> memory;
    size_t size;

public:
    RAM(size_t sizeBytes = 256);
    void write(const std::bitset<8>& address, const std::bitset<8>& data);
    std::bitset<8> read(const std::bitset<8>& address) const;
    void loadProgram(const std::vector<std::bitset<8>>& program, int startAddress = 0);
    size_t getSize() const;
    void dump(int start = 0, int length = 16) const;
};

#endif // RAM_HPP
