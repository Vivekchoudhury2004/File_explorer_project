// Day2: list files + change directory
#include <iostream>
#include <filesystem>
#include <string>

namespace fs = std::filesystem;

void listDir(const fs::path &p) {
    std::cout << "Listing: " << p << "\n";
    try {
        for (auto &entry : fs::directory_iterator(p)) {
            std::cout << (entry.is_directory() ? "[DIR]  " : "[FILE] ") 
                      << entry.path().filename().string() << "\n";
        }
    } catch (const std::exception &e) {
        std::cout << "Error: " << e.what() << "\n";
    }
}

int main() {
    fs::path current = fs::current_path();
    while (true) {
        std::cout << "\nCurrent folder: " << current << "\n";
        listDir(current);
        std::cout << "\nCommands: cd <name>   up   quit\n> ";
        std::string cmd;
        if (! (std::cin >> cmd)) break;
        if (cmd == "quit") break;
        if (cmd == "up") {
            if (current.has_parent_path()) current = current.parent_path();
        } else if (cmd == "cd") {
            std::string name; std::cin >> name;
            fs::path newp = current / name;
            if (fs::exists(newp) && fs::is_directory(newp)) current = newp;
            else std::cout << "Folder not found: " << name << "\n";
        } else {
            std::cout << "Unknown command\n";
        }
    }
    std::cout << "Bye!\n";
    return 0;
}
