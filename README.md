# File Explorer Application - Capstone Project

## Overview
This is a console-based File Explorer Application developed in C++ using the C++17 standard. The purpose of this project is to understand file management, directory navigation, and basic interaction with the operating system using the C++ `<filesystem>` library.

The project was developed progressively over five days, where new features were added each day to build a fully functional file explorer program for terminal use. It helps in learning how file systems work and how common operations such as creating, copying, moving, and deleting files are performed programmatically.

---

## Day-wise Development Progress

### Day 1: Basic Listing
- Displays the current working directory
- Lists all files and folders inside the current directory

### Day 2: Navigation
- Navigate inside a folder using: `cd <folderName>`
- Navigate to the parent directory using: `up`

### Day 3: File Operations
- Create a new file in the current directory
- Copy a file to a new file name
- Move/Rename a file
- Delete a file permanently

### Day 4: Search and Details
- Search files or directories by name (recursive search)
- Display file sizes when listing directory contents

### Day 5: Permissions and Help Menu
- Display basic file permissions: read, write, execute
- Provide a help command showing all available commands

---

## Commands List

| Command | Description |
|--------|-------------|
| cd <folder> | Enter a directory |
| up | Go to parent directory |
| create <file> | Create a new file |
| copy <src> <dest> | Copy file to a new name |
| move <src> <dest> | Rename or move file |
| del <file> | Delete a file |
| search <keyword> | Search files/folders by name |
| help | Display the command help menu |
| quit | Exit the program |

---

## Requirements
- Windows OS with MSYS2 and MinGW64 installed
- GCC (G++) compiler with C++17 support

---

## How to Compile and Run

1. Open **MSYS2 MINGW64** terminal.
2. Navigate to your project folder:
