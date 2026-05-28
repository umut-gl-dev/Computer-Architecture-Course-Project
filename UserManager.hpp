#ifndef USERMANAGER_HPP
#define USERMANAGER_HPP

#include <string>
#include <map>
#include <vector>

struct User {
    std::string username;
    std::string password;
};

class UserManager {
private:
    std::map<std::string, User> users;
    std::string currentUser;
    
    void loadUsers();
    void saveUsers();

public:
    UserManager();
    
    bool registerUser(const std::string& username, const std::string& password);
    bool login(const std::string& username, const std::string& password);
    void logout();
    
    std::string getCurrentUser() const;
    bool isLoggedIn() const;
    bool exists(const std::string& username) const;
    
    // Deprecated but kept for signature check if needed, otherwise removed
    std::string serialize() const;
    void deserialize(const std::string& data);
};

#endif // USERMANAGER_HPP
