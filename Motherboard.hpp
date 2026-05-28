#ifndef MOTHERBOARD_HPP
#define MOTHERBOARD_HPP

#include "RAM.hpp"
#include "GPU.hpp"
#include "Storage.hpp"

class Motherboard {
public:
    RAM ram;
    GPU gpu;
    Storage storage;

    Motherboard();
};

#endif // MOTHERBOARD_HPP
