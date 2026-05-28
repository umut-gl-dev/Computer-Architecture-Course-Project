#include "CPU.hpp"
#include "Motherboard.hpp"
#include <iostream>
#include <sstream>

CPU::CPU() : bus(nullptr), halted(false) {
    reset();
}

void CPU::connectToMotherboard(Motherboard* mb) {
    bus = mb;
}

void CPU::reset() {
    R0.reset(); R1.reset(); R2.reset(); R3.reset();
    PC.reset();
    IR.reset();
    FLAGS.reset();
    halted = false;
}

// Bitwise Full Adder Implementation
std::bitset<8> CPU::aluAdd(std::bitset<8> a, std::bitset<8> b) {
    std::bitset<8> sum;
    bool carry = false;
    for (int i = 0; i < 8; ++i) {
        bool bitA = a[i];
        bool bitB = b[i];
        // Sum = A XOR B XOR Carry
        sum[i] = bitA ^ bitB ^ carry;
        // Carry = (A AND B) OR (Carry AND (A XOR B))
        carry = (bitA & bitB) | (carry & (bitA ^ bitB));
    }
    // Optional: Set Overflow flag if carry is set at last bit (logic varies for signed/unsigned)
    FLAGS[1] = carry; 
    return sum;
}

// Subtraction using 2's Complement: A - B = A + (~B + 1)
std::bitset<8> CPU::aluSub(std::bitset<8> a, std::bitset<8> b) {
    std::bitset<8> bComplement = aluNot(b);
    std::bitset<8> one("00000001");
    std::bitset<8> negativeB = aluAdd(bComplement, one);
    return aluAdd(a, negativeB);
}

std::bitset<8> CPU::aluAnd(std::bitset<8> a, std::bitset<8> b) { return a & b; }
std::bitset<8> CPU::aluOr(std::bitset<8> a, std::bitset<8> b) { return a | b; }
std::bitset<8> CPU::aluXor(std::bitset<8> a, std::bitset<8> b) { return a ^ b; }
std::bitset<8> CPU::aluNot(std::bitset<8> a) { return ~a; }

void CPU::setZeroFlag(const std::bitset<8>& result) {
    FLAGS[0] = result.none();
}

std::bitset<8>& CPU::getRegister(int index) {
    switch (index) {
        case 0: return R0;
        case 1: return R1;
        case 2: return R2;
        case 3: return R3;
        default: return R0; // Fallback
    }
}

void CPU::step() {
    if (halted || !bus) return;

    // --- FETCH ---
    IR = bus->ram.read(PC);
    // Increment PC (using ALU logic for correctness)
    PC = aluAdd(PC, std::bitset<8>(1));

    // --- DECODE & EXECUTE ---
    // Instruction Format: [OpCode: 4 bits][Mod/Reg: 4 bits] approx logic
    // We'll extract opcode from upper 4 bits
    unsigned long byteVal = IR.to_ulong();
    unsigned long opCode = (byteVal >> 4) & 0xF;
    unsigned long operands = byteVal & 0xF;

    // Decode Helpers
    int r1Idx = (operands >> 2) & 0x3;
    int r2Idx = operands & 0x3;

    switch (opCode) {
        case 0x0: // NOP
            break;
        case 0x1: // LOAD R, [Addr] -> Loads byte from memory address (Addr is next byte)
        {
            // Need to fetch next byte for Address
            std::bitset<8> addr = bus->ram.read(PC);
            PC = aluAdd(PC, std::bitset<8>(1));
            getRegister(r1Idx) = bus->ram.read(addr);
            break;
        }
        case 0x2: // STORE R, [Addr]
        {
            std::bitset<8> addr = bus->ram.read(PC);
            PC = aluAdd(PC, std::bitset<8>(1));
            bus->ram.write(addr, getRegister(r1Idx));
            break;
        }
        case 0x3: // SET R, Imm -> Next byte is Imm (simplification)
        {
             // For strict 4-bit Immediate inside instruction [Op:4][R:2][Imm:2]? Too small.
             // We will use 2-byte instruction for SET as well for simplicity.
             std::bitset<8> imm = bus->ram.read(PC);
             PC = aluAdd(PC, std::bitset<8>(1));
             getRegister(r1Idx) = imm;
             break;
        }
        case 0x4: // ADD R1, R2
        {
            std::bitset<8> res = aluAdd(getRegister(r1Idx), getRegister(r2Idx));
            getRegister(r1Idx) = res;
            setZeroFlag(res);
            break;
        }
        case 0x5: // SUB R1, R2
        {
            std::bitset<8> res = aluSub(getRegister(r1Idx), getRegister(r2Idx));
            getRegister(r1Idx) = res;
            setZeroFlag(res);
            break;
        }
        case 0x6: // AND R1, R2
        {
            std::bitset<8> res = aluAnd(getRegister(r1Idx), getRegister(r2Idx));
            getRegister(r1Idx) = res;
            setZeroFlag(res);
            break;
        }
        case 0x7: // OR R1, R2
        {
            std::bitset<8> res = aluOr(getRegister(r1Idx), getRegister(r2Idx));
            getRegister(r1Idx) = res;
            setZeroFlag(res);
            break;
        }
        case 0x8: // XOR R1, R2
        {
            std::bitset<8> res = aluXor(getRegister(r1Idx), getRegister(r2Idx));
            getRegister(r1Idx) = res;
            setZeroFlag(res);
            break;
        }
        case 0x9: // NOT R1
        {
            std::bitset<8> res = aluNot(getRegister(r1Idx));
            getRegister(r1Idx) = res;
            setZeroFlag(res);
            break;
        }
        case 0xA: // JMP Addr
        {
            std::bitset<8> addr = bus->ram.read(PC);
            PC = addr; // Jump directly
            break;
        }
        case 0xB: // JZ Addr
        {
            std::bitset<8> addr = bus->ram.read(PC);
            PC = aluAdd(PC, std::bitset<8>(1)); // Skip addr byte if not jumping
            if (FLAGS[0]) { // If Zero flag set
                PC = addr;
            }
            break;
        }
        case 0xC: // JNZ Addr
        {
            std::bitset<8> addr = bus->ram.read(PC);
            PC = aluAdd(PC, std::bitset<8>(1));
            if (!FLAGS[0]) {
                PC = addr;
            }
            break;
        }
        case 0xD: // IN R
        {
            // Wait for input? For simplicity, we might skip input or assume buffer.
            // Let's prompt on console:
            std::cout << "INPUT [" << r1Idx << "]: ";
            int val;
            std::cin >> val;
            getRegister(r1Idx) = std::bitset<8>(val);
            break;
        }
        case 0xE: // OUT R
        {
            std::cout << "OUT [" << r1Idx << "]: " << getRegister(r1Idx).to_ulong() << std::endl;
            bus->gpu.writeInt((int)getRegister(r1Idx).to_ulong());
            break;
        }
        case 0xF: // HALT
            halted = true;
            break;
        default:
            std::cerr << "Unknown OpCode: " << opCode << std::endl;
            break;
    }
}

bool CPU::isHalted() const { return halted; }

std::string CPU::getStateString() const {
    std::stringstream ss;
    ss << "PC:" << PC.to_ulong() << " | ";
    ss << "R0:" << R0.to_ulong() << " R1:" << R1.to_ulong() << " R2:" << R2.to_ulong() << " R3:" << R3.to_ulong();
    ss << " | Z:" << FLAGS[0];
    return ss.str();
}
