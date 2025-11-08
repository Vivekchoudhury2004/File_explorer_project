// Day4: all previous + search and show size
#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>

namespace fs = std::filesystem;

void listDir(const fs::path &p) {
    std::cout << "Listing: " << p << "\n";
    try {
        for (auto &entry : fs::directory_iterator(p)) {
            auto f = entry.path();
            std::cout << (entry.is_directory() ? "[DIR]  " : "[FILE] ")
                      << f.filename().string();
            if (fs::is_regular_file(f)) std::cout << "  (" << fs::file_size(f) << " bytes)";
            std::cout << "\n";
        }
    } catch (const std::exception &e) {
        std::cout << "Error: " << e.what() << "\n";
    }
}

void search(const fs::path &start, const std::string &term) {
    std::cout << "Searching for '" << term << "' under " << start << "\n";
    try {
        for (auto &entry : fs::recursive_directory_iterator(start)) {
            if (entry.path().filename().string().find(term) != std::string::npos) {
                std::cout << (entry.is_directory() ? "[DIR]  " : "[FILE] ")
                          << entry.path().string() << "\n";
            }
        }
    } catch (const std::exception &e) {
        std::cout << "Search error: " << e.what() << "\n";
    }
}

int main() {
    fs::path current = fs::current_path();
    while (true) {
        std::cout << "\nCurrent folder: " << current << "\n";
        listDir(current);
        std::cout << "\nCommands:\n cd <name>  up  create <name>  copy <s> <d>\n move <s> <d>  del <name>  search <term>  quit\n> ";
        std::string cmd; if (!(std::cin >> cmd)) break;
        if (cmd == "quit") break;
        else if (cmd == "search") {
            std::string term; std::cin >> term;
            search(current, term);
        } else if (cmd == "up") {
            if (current.has_parent_path()) current = current.parent_path();
        } else if (cmd == "cd") {
            std::string name; std::cin >> name;
            fs::path newp = current / name;
            if (fs::exists(newp) && fs::is_directory(newp)) current = newp;
            else std::cout << "Folder not found: " << name << "\n";
        } else if (cmd == "create") {
            std::string name; std::cin >> name; std::ofstream(current / name) << "Created\n";
        } else if (cmd == "copy") { std::string s,d; std::cin >> s >> d; fs::copy_file(current/s, current/d, fs::copy_options::overwrite_existing); }
        else if (cmd == "move") { std::string s,d; std::cin >> s >> d; fs::rename(current/s, current/d); }
        else if (cmd == "del") { std::string name; std::cin >> name; fs::remove(current/name); }
        else std::cout << "Unknown command\n";
    }
    std::cout << "Bye!\n";
    return 0;
}
