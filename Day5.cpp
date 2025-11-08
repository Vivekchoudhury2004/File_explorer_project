// Day5: final explorer - nav, ops, search, permissions
#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>
#include <system_error>

namespace fs = std::filesystem;

void listDir(const fs::path &p) {
    std::cout << "Listing: " << p << "\n";
    for (auto &entry : fs::directory_iterator(p)) {
        auto f = entry.path();
        std::cout << (entry.is_directory() ? "[DIR]  " : "[FILE] ")
                  << f.filename().string();
        if (fs::is_regular_file(f)) std::cout << "  (" << fs::file_size(f) << " bytes)";
        std::cout << "  ";
        // show simple perms
        std::error_code ec;
        fs::perms pr = fs::status(f, ec).permissions();
        if (!ec) {
            std::cout << ((pr & fs::perms::owner_read) != fs::perms::none ? "r" : "-")
                      << ((pr & fs::perms::owner_write) != fs::perms::none ? "w" : "-")
                      << ((pr & fs::perms::owner_exec) != fs::perms::none ? "x" : "-");
        } else std::cout << "perm?";
        std::cout << "\n";
    }
}

void search(const fs::path &start, const std::string &term) {
    std::cout << "Searching for '" << term << "' under " << start << "\n";
    for (auto &entry : fs::recursive_directory_iterator(start)) {
        if (entry.path().filename().string().find(term) != std::string::npos) {
            std::cout << (entry.is_directory() ? "[DIR]  " : "[FILE] ")
                      << entry.path().string() << "\n";
        }
    }
}

void help() {
    std::cout << "Commands:\n"
                 " cd <name>        - enter folder\n"
                 " up               - go to parent folder\n"
                 " create <name>    - create a text file\n"
                 " copy <s> <d>     - copy file s -> d\n"
                 " move <s> <d>     - move/rename\n"
                 " del <name>       - delete file\n"
                 " search <term>    - search names recursively\n"
                 " quit             - exit\n";
}

int main() {
    fs::path current = fs::current_path();
    std::cout << "File Explorer (Day 5) - type 'help' for commands\n";
    while (true) {
        std::cout << "\nCurrent: " << current << "\n";
        listDir(current);
        std::cout << "\n> ";
        std::string cmd; if (!(std::cin >> cmd)) break;
        try {
            if (cmd == "quit") break;
            else if (cmd == "help") help();
            else if (cmd == "up") { if (current.has_parent_path()) current = current.parent_path(); }
            else if (cmd == "cd") { std::string name; std::cin >> name; fs::path newp = current / name; if (fs::exists(newp) && fs::is_directory(newp)) current = newp; else std::cout << "No folder\n"; }
            else if (cmd == "create") { std::string name; std::cin >> name; std::ofstream(current / name) << "Created\n"; }
            else if (cmd == "copy") { std::string s,d; std::cin >> s >> d; fs::copy_file(current/s, current/d, fs::copy_options::overwrite_existing); }
            else if (cmd == "move") { std::string s,d; std::cin >> s >> d; fs::rename(current/s, current/d); }
            else if (cmd == "del") { std::string name; std::cin >> name; fs::remove(current/name); }
            else std::cout << "Unknown command. Type 'help'.\n";
        } catch (const std::exception &e) { std::cout << "Operation failed: " << e.what() << "\n"; }
    }
    std::cout << "Goodbye!\n";
    return 0;
}
