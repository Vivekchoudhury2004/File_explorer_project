// Day1: list files in current directory
#include <iostream>
#include <filesystem>

namespace fs = std::filesystem;

int main() {
    std::cout << "Simple File Explorer - Day 1: List files\n\n";
    fs::path p = fs::current_path();
    std::cout << "Current folder: " << p << "\n\n";

    try {
        for (auto &entry : fs::directory_iterator(p)) {
            std::cout << (entry.is_directory() ? "[DIR]  " : "[FILE] ") 
                      << entry.path().filename().string() << "\n";
        }
    } catch (const std::exception &e) {
        std::cout << "Error reading directory: " << e.what() << "\n";
    }
    return 0;
}
