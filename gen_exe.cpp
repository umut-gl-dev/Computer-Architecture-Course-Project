#include <iostream>
#include <fstream>
#include <iostream>
#include <fstream>
#include <vector>
#include <cstdint>

int main() {
    // Addition Demo Program from Storage.cpp
    // 0: LOAD R0, 5 (0011 0000, 0000 0101) => SET R0, 5
    // 2: LOAD R1, 3 (0011 0100, 0000 0011) => SET R1, 3
    // 4: ADD R0, R1 (0100 0001)            => R0 = R0 + R1
    // 5: OUT R0     (1110 0000)            => OUT R0
    // 6: HALT       (1111 0000)            => HALT
    
    std::vector<uint8_t> prog = {
        0b00110000, 0b00000101, // SET R0, 5
        0b00110100, 0b00000011, // SET R1, 3
        0b01000001,             // ADD R0, R1
        0b11100000,             // OUT R0
        0b11110000              // HALT
    };

    std::ofstream ofs("sample.exe", std::ios::binary);
    ofs.write(reinterpret_cast<char*>(prog.data()), prog.size());
    ofs.close();
    
    std::cout << "sample.exe created.\n";
    return 0;
}
