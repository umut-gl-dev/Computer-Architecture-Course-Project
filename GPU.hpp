#ifndef GPU_HPP
#define GPU_HPP

#include <bitset>
#include <string>
#include <vector>

class GPU {
private:
    std::vector<std::string> buffer; // Text buffer line by line

public:
    GPU();
    void writeChar(char c);
    void writeInt(int val);
    void clear();
    void render() const;
};

#endif // GPU_HPP
