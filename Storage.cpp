#include "Storage.hpp"
#include <iostream>
#include <fstream>

Storage::Storage() {
    rootPath = fs::current_path() / "bmo_fs";
    usersPath = rootPath / "users";
    init();
}

void Storage::init() {
    if (!fs::exists(rootPath)) fs::create_directory(rootPath);
    if (!fs::exists(usersPath)) fs::create_directory(usersPath);
    
    // Create root user dir if not exists
    initUserDir("root");
}

void Storage::initUserDir(const std::string& username) {
    fs::path uDir = usersPath / username;
    if (!fs::exists(uDir)) {
        fs::create_directory(uDir);
    }
}

fs::path Storage::getCurrentDir(const std::string& user) {
    if (userCurrentDirs.find(user) == userCurrentDirs.end()) {
        userCurrentDirs[user] = usersPath / user;
    }
    return userCurrentDirs[user];
}

std::string Storage::getCurrentPathRelative(const std::string& user) {
    fs::path curr = getCurrentDir(user);
    // Return path relative to user home for cleaner display, or generic logical path
    // Let's show relative to bmo_fs for clarity or just "/" if at home
    fs::path home = usersPath / user;
    
    // Simple logic: if constructed path starts with home, strip it
    std::string full = curr.string();
    std::string h = home.string();
    
    if (full == h) return "/";
    if (full.find(h) == 0) {
        return full.substr(h.length()); // Returns /subdir
    }
    return full; // Fallback
}

fs::path Storage::resolvePath(const std::string& name, const std::string& user) {
    fs::path curr = getCurrentDir(user);
    return curr / name;
}

bool Storage::isPathAllowed(const fs::path& target, const std::string& user) {
    // Sandbox check: User should not go above their directory unless root
    fs::path home = usersPath / user;
    fs::path absTarget = fs::absolute(target);
    fs::path absHome = fs::absolute(home);
    
    if (user == "root") return true; 
    
    // Check if target starts with home
    std::string t = absTarget.string();
    std::string h = absHome.string();
    return t.find(h) == 0;
}

void Storage::makeDirectory(const std::string& name, const std::string& user) {
    fs::path target = resolvePath(name, user);
    if (fs::exists(target)) {
        std::cout << "Error: Directory exists.\n";
        return;
    }
    if (!isPathAllowed(target, user)) {
        std::cout << "Error: Permission denied (Sandbox).\n";
        return;
    }
    fs::create_directory(target);
}

void Storage::createFile(const std::string& name, const std::string& user) {
    fs::path target = resolvePath(name, user);
    if (fs::exists(target)) {
        std::cout << "Error: File exists.\n";
        return;
    }
    std::ofstream ofs(target);
    ofs.close();
}

void Storage::changeDirectory(const std::string& path, const std::string& user) {
    fs::path curr = getCurrentDir(user);
    fs::path target;
    
    if (path == "..") {
        target = curr.parent_path();
    } else if (path == "/") {
        target = usersPath / user;
    } else {
        target = curr / path;
    }
    
    if (fs::exists(target) && fs::is_directory(target)) {
        // Enforce sandbox
        // Actually, let's normalize
        target = fs::canonical(target);
        if (isPathAllowed(target, user)) {
             userCurrentDirs[user] = target;
        } else {
            std::cout << "Permission denied: Cannot go above home directory.\n";
        }
    } else {
        std::cout << "Directory not found.\n";
    }
}

std::vector<std::string> Storage::listDirectory(const std::string& user) {
    fs::path curr = getCurrentDir(user);
    std::vector<std::string> list;
    for (const auto& entry : fs::directory_iterator(curr)) {
        std::string name = entry.path().filename().string();
        if (entry.is_directory()) name += "/";
        list.push_back(name);
    }
    return list;
}

std::string Storage::readFile(const std::string& name, const std::string& user) {
    fs::path target = resolvePath(name, user);
    if (!fs::exists(target) || fs::is_directory(target)) return "Error: File not found.";
    
    if (!isPathAllowed(target, user)) return "Error: Permission Denied.";

    std::ifstream ifs(target);
    std::string content((std::istreambuf_iterator<char>(ifs)), (std::istreambuf_iterator<char>()));
    return content;
}

void Storage::writeFile(const std::string& name, const std::string& content, const std::string& user, bool append) {
     fs::path target = resolvePath(name, user);
     if (!isPathAllowed(target, user)) {
         std::cout << "Error: Permission Denied.\n";
         return;
     }

     std::ios_base::openmode mode = std::ios::out;
     if (append) mode |= std::ios::app;
     else mode |= std::ios::trunc;

     std::ofstream ofs(target, mode);
     ofs << content;
}

std::vector<uint8_t> Storage::readBinaryFile(const std::string& name, const std::string& user) {
    fs::path target = resolvePath(name, user);
    if (!fs::exists(target) || fs::is_directory(target)) return {};
    if (!isPathAllowed(target, user)) return {};

    std::ifstream ifs(target, std::ios::binary);
    return std::vector<uint8_t>((std::istreambuf_iterator<char>(ifs)), std::istreambuf_iterator<char>());
}

void Storage::writeBinaryFile(const std::string& name, const std::vector<uint8_t>& data, const std::string& user) {
    fs::path target = resolvePath(name, user);
    if (!isPathAllowed(target, user)) return;

    std::ofstream ofs(target, std::ios::binary);
    ofs.write(reinterpret_cast<const char*>(data.data()), data.size());
}

void Storage::removeFile(const std::string& name, const std::string& user) {
    fs::path target = resolvePath(name, user);
    if (!fs::exists(target) || fs::is_directory(target)) {
        std::cout << "Error: Not a file.\n";
        return;
    }
    if(isPathAllowed(target, user)) fs::remove(target);
}

void Storage::removeDirectory(const std::string& name, const std::string& user) {
    fs::path target = resolvePath(name, user);
    if (!fs::exists(target) || !fs::is_directory(target)) {
        std::cout << "Error: Not a directory.\n";
        return;
    }
    if (isPathAllowed(target, user)) fs::remove_all(target);
}

std::vector<std::bitset<8>> Storage::loadProgram(const std::string& name) {
    // Existing helper
    std::vector<std::bitset<8>> demoProg;
    if (name == "addition_demo") {
        demoProg.push_back(std::bitset<8>("00110000"));
        demoProg.push_back(std::bitset<8>("00000101"));
        demoProg.push_back(std::bitset<8>("00110100"));
        demoProg.push_back(std::bitset<8>("00000011"));
        demoProg.push_back(std::bitset<8>("01000001"));
        demoProg.push_back(std::bitset<8>("11100000"));
        demoProg.push_back(std::bitset<8>("11110000"));
    }
    return demoProg;
}
