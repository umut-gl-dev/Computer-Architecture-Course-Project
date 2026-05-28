#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include "Computer.hpp"
#include "TextEditor.hpp"

std::vector<std::string> split(const std::string& s) {
    std::vector<std::string> tokens;
    std::stringstream ss(s);
    std::string item;
    while (ss >> item) tokens.push_back(item);
    return tokens;
}

void runShell(Computer& pc) {
    std::string line;
    std::cout << "--- BMO OS v3.0 (Real FS) ---" << std::endl;

    while (true) {
        if (!pc.userManager.isLoggedIn()) {
            std::cout << "\nLOGIN REQUIRED\nUsername: ";
            std::string user, pass;
            std::getline(std::cin, user);
            std::cout << "Password: ";
            std::getline(std::cin, pass); 
            
            if (pc.userManager.login(user, pass)) {
                std::cout << "Welcome, " << user << "!\n";
            } else {
                std::cout << "Invalid credentials.\n";
            }
            continue;
        }

        std::string currentUser = pc.userManager.getCurrentUser();
        // Storage uses fs::path, need string conversion for prompt
        std::string currentPath = pc.getMB().storage.getCurrentPathRelative(currentUser);
        std::cout << "[" << currentUser << "@" << currentPath << "] $ ";
        
        std::getline(std::cin, line);
        if (line.empty()) continue;

        auto args = split(line);
        std::string cmd = args[0];

        if (cmd == "exit") {
            pc.shutdown();
            break;
        } else if (cmd == "logout") {
            pc.userManager.logout();
        } else if (cmd == "help") {
            std::cout << "Commands: boot, login, logout, useradd, ls, cd, mkdir, rmdir, touch, rm, cat, edit, run, sysinfo, exit\n";
        } else if (cmd == "boot") {
            pc.powerOn(); 
        } else if (cmd == "useradd") {
            if (currentUser != "root") {
                std::cout << "Only root can add users.\n";
            } else if (args.size() < 3) {
                std::cout << "Usage: useradd <username> <password>\n";
            } else {
                if (pc.userManager.registerUser(args[1], args[2])) {
                    std::cout << "User created.\n";
                } else {
                    std::cout << "User already exists.\n";
                }
            }
        } else if (cmd == "ls") {
            auto list = pc.getMB().storage.listDirectory(currentUser);
            for (const auto& item : list) std::cout << item << "\n";
        } else if (cmd == "mkdir") {
            if (args.size() < 2) std::cout << "Usage: mkdir <name>\n";
            else pc.getMB().storage.makeDirectory(args[1], currentUser);
        } else if (cmd == "rmdir") {
            if (args.size() < 2) std::cout << "Usage: rmdir <name>\n";
            else pc.getMB().storage.removeDirectory(args[1], currentUser);
        } else if (cmd == "cd") {
            if (args.size() < 2) std::cout << "Usage: cd <path>\n";
            else pc.getMB().storage.changeDirectory(args[1], currentUser);
        } else if (cmd == "touch") {
            if (args.size() < 2) std::cout << "Usage: touch <name>\n";
            else pc.getMB().storage.createFile(args[1], currentUser);
        } else if (cmd == "rm") {
            if (args.size() < 2) std::cout << "Usage: rm <name>\n";
            else pc.getMB().storage.removeFile(args[1], currentUser);
        } else if (cmd == "cat") {
            if (args.size() < 2) std::cout << "Usage: cat <name>\n";
            else std::cout << pc.getMB().storage.readFile(args[1], currentUser) << "\n";
        } else if (cmd == "edit") {
             if (args.size() < 2) std::cout << "Usage: edit <name> [-a:append]\n";
             else {
                 bool append = false;
                 if (args.size() > 2 && args[2] == "-a") append = true;
                 TextEditor::open(args[1], currentUser, pc.getMB().storage, append);
             }
        } else if (cmd == "sysinfo") {
            pc.printSystemStats();
        } else if (cmd == "sysinfo") {
            pc.printSystemStats();
        } else if (cmd == "ps") {
            pc.ps();
        } else if (cmd == "run") {
            if (args.size() > 1) {
                // run <file.exe>
                pc.exec(args[1]);
                pc.run();
            } else {
                // Just run whatever is in RAM
                pc.run();
            }
        } else if (cmd == "clear") {
             #ifdef _WIN32
                system("cls");
            #else
                system("clear");
            #endif
        } else {
            std::cout << "Unknown command.\n";
        }
    }
}

int main() {
    Computer myComputer;
    myComputer.powerOn();
    runShell(myComputer);
    return 0;
}
