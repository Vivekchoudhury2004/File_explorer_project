// Day3: navigation + create/copy/move/delete files
#include <iostream>
#include <filesystem>
#include <fstream>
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
        std::cout << "\nCommands:\n"
                     " cd <name>   up   create <name>   copy <src> <dst>\n"
                     " move <src> <dst>   del <name>   quit\n> ";
        std::string cmd; 
        if (!(std::cin >> cmd)) break;

        if (cmd == "quit") break;
        else if (cmd == "up") {
            if (current.has_parent_path()) current = current.parent_path();
        } else if (cmd == "cd") {
            std::string name; std::cin >> name;
            fs::path newp = current / name;
            if (fs::exists(newp) && fs::is_directory(newp)) current = newp;
            else std::cout << "Folder not found: " << name << "\n";
        } else if (cmd == "create") {
            std::string name; std::cin >> name;
            fs::path f = current / name;
            std::ofstream ofs(f.string());
            ofs << "Created by File Explorer\n";
            ofs.close();
            std::cout << "Created file: " << name << "\n";
        } else if (cmd == "copy") {
            std::string s,d; std::cin >> s >> d;
            fs::path src = current / s, dst = current / d;
            try {
                fs::copy_file(src, dst, fs::copy_options::overwrite_existing);
                std::cout << "Copied " << s << " to " << d << "\n";
            } catch (const std::exception &e) { std::cout << "Copy error: " << e.what() << "\n"; }
        } else if (cmd == "move") {
            std::string s,d; std::cin >> s >> d;
            fs::path src = current / s, dst = current / d;
            try {
                fs::rename(src, dst);
                std::cout << "Moved/renamed " << s << " to " << d << "\n";
            } catch (const std::exception &e) { std::cout << "Move error: " << e.what() << "\n"; }
        } else if (cmd == "del") {
            std::string name; std::cin >> name;
            fs::path f = current / name;
            try {
                if (fs::remove(f)) std::cout << "Deleted " << name << "\n";
                else std::cout << "Could not delete " << name << "\n";
            } catch (const std::exception &e) { std::cout << "Delete error: " << e.what() << "\n"; }
        } else {
            std::cout << "Unknown command\n";
        }
    }
    std::cout << "Bye!\n";
    return 0;
}
