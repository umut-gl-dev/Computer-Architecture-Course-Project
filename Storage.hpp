#ifndef STORAGE_HPP
#define STORAGE_HPP

#include <string>
#include <vector>
#include <map>
#include <filesystem>
#include <bitset>

namespace fs = std::filesystem;

class Storage {
private:
    fs::path rootPath;
    fs::path usersPath;
    std::map<std::string, fs::path> userCurrentDirs; // Current absolute path per user

public:
    Storage();
    
    // Core setup
    void init();
    void initUserDir(const std::string& username);

    // FS Operations
    fs::path getCurrentDir(const std::string& user);
    std::string getCurrentPathRelative(const std::string& user); // For display
    
    void makeDirectory(const std::string& name, const std::string& user);
    void createFile(const std::string& name, const std::string& user);
    void changeDirectory(const std::string& path, const std::string& user);
    std::vector<std::string> listDirectory(const std::string& user);
    
    // Text File Ops
    std::string readFile(const std::string& name, const std::string& user);
    void writeFile(const std::string& name, const std::string& content, const std::string& user, bool append);
    
    // Binary File Ops
    std::vector<uint8_t> readBinaryFile(const std::string& name, const std::string& user);
    void writeBinaryFile(const std::string& name, const std::vector<uint8_t>& data, const std::string& user);

    void removeFile(const std::string& name, const std::string& user);
    void removeDirectory(const std::string& name, const std::string& user);
    
    // Binary program loader
    std::vector<std::bitset<8>> loadProgram(const std::string& name);
    
    // Helpers
    fs::path resolvePath(const std::string& name, const std::string& user);
    bool isPathAllowed(const fs::path& target, const std::string& user);
};

#endif // STORAGE_HPP
