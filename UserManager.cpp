#include "UserManager.hpp"
#include "Storage.hpp"
#include <sstream>
#include <fstream>
#include <filesystem>
#include <iostream>

namespace fs = std::filesystem;

// External dependency on storage to init dir? 
// Or just use fs directly since we are moving to Real FS structure.
// We will look for "vm_fs/users.config"

const std::string CONFIG_FILE = "vm_fs/users.config";

UserManager::UserManager() : currentUser("") {
    loadUsers();
    if (users.empty()) {
        registerUser("root", "admin");
    }
}

void UserManager::saveUsers() {
    std::ofstream out(CONFIG_FILE);
    for (const auto& pair : users) {
        out << pair.second.username << " " << pair.second.password << "\n";
    }
}

void UserManager::loadUsers() {
    if (!fs::exists(CONFIG_FILE)) return;
    std::ifstream in(CONFIG_FILE);
    std::string u, p;
    while (in >> u >> p) {
        users[u] = {u, p};
    }
}

bool UserManager::registerUser(const std::string& username, const std::string& password) {
    if (users.find(username) != users.end()) return false;
    users[username] = {username, password};
    
    // Create directory
    fs::path uDir = fs::path("vm_fs") / "users" / username;
    if (!fs::exists(uDir)) fs::create_directories(uDir);
    
    saveUsers();
    return true;
}

bool UserManager::login(const std::string& username, const std::string& password) {
    if (users.find(username) != users.end() && users[username].password == password) {
        currentUser = username;
        return true;
    }
    return false;
}

void UserManager::logout() {
    currentUser = "";
}

std::string UserManager::getCurrentUser() const {
    return currentUser;
}

bool UserManager::isLoggedIn() const {
    return !currentUser.empty();
}

bool UserManager::exists(const std::string& username) const {
    return users.find(username) != users.end();
}

// Deprecated in Phase 3
std::string UserManager::serialize() const { return ""; }
void UserManager::deserialize(const std::string& data) {}
