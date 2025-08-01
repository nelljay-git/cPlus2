#include <iostream>
#include <string>
#include <vector>
#include <cstring>

#ifdef _WIN32
    #include <direct.h>
    #include <windows.h>
    #define getcwd _getcwd
#else
    #include <dirent.h>
    #include <sys/stat.h>
    #include <unistd.h>
#endif

void clearConsole() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

std::string getCurrentDir() {
    char buff[FILENAME_MAX];
    getcwd(buff, FILENAME_MAX);
    return std::string(buff);
}

void listAllFiles(const std::string& dir) {
    std::cout << "Files in: " << dir << "\n";
#ifdef _WIN32
    WIN32_FIND_DATA fd;
    HANDLE hFind = FindFirstFile((dir + "\\*").c_str(), &fd);
    if (hFind != INVALID_HANDLE_VALUE) {
        do {
            if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
                std::cout << fd.cFileName << "\n";
        } while (FindNextFile(hFind, &fd));
        FindClose(hFind);
    }
#else
    DIR* dp = opendir(dir.c_str());
    if (dp) {
        struct dirent* ep;
        while ((ep = readdir(dp))) {
            if (ep->d_type == DT_REG)
                std::cout << ep->d_name << "\n";
        }
        closedir(dp);
    }
#endif
}

void createDirectory() {
    clearConsole();
    std::cout << "=== Create Directory ===\n";
    std::string dirName;
    std::cout << "Enter the name of the new directory: ";
    std::getline(std::cin, dirName);
    if (dirName.empty()) {
        std::cout << "Directory name cannot be empty.\n";
        std::cin.get();
        return;
    }
#ifdef _WIN32
    if (_mkdir(dirName.c_str()) == 0)
        std::cout << "Directory created successfully.\n";
    else
        std::cout << "Error: Directory may already exist.\n";
#else
    if (mkdir(dirName.c_str(), 0755) == 0)
        std::cout << "Directory created successfully.\n";
    else
        std::cout << "Error: Directory may already exist.\n";
#endif
    std::cout << "Press Enter to continue...";
    std::cin.get();
}

void changeDirectory() {
    clearConsole();
    std::cout << "=== Change Directory ===\n";
    std::cout << "Current Directory: " << getCurrentDir() << "\n";
    std::string newDir;
    std::cout << "Enter path to change directory to: ";
    std::getline(std::cin, newDir);
    if (newDir.empty()) {
        std::cout << "Path cannot be empty.\n";
    } else if (chdir(newDir.c_str()) == 0) {
        std::cout << "Changed directory successfully to " << getCurrentDir() << "\n";
    } else {
        std::cout << "Error: Directory does not exist or cannot be accessed.\n";
    }
    std::cout << "Press Enter to continue...";
    std::cin.get();
}

void listFiles() {
    int choice;
    std::string currentPath = getCurrentDir();
    while (true) {
        clearConsole();
        std::cout << "=== List Files ===\n";
        std::cout << "Current Directory: " << currentPath << "\n";
        std::cout << "[1] List All Files\n";
        std::cout << "[2] Back to Main Menu\n";
        std::cout << "Enter your choice: ";
        std::cin >> choice;
        std::cin.ignore();
        if (choice == 2) break;
        if (choice == 1) {
            listAllFiles(currentPath);
        } else {
            std::cout << "Invalid choice. Try again.\n";
        }
        std::cout << "Press Enter to continue...";
        std::cin.get();
    }
}

void mainMenu() {
    int choice;
    while (true) {
        clearConsole();
        std::cout << "=== Directory Management System ===\n";
        std::cout << "[1] List Files\n";
        std::cout << "[2] Create Directory\n";
        std::cout << "[3] Change Directory\n";
        std::cout << "[4] Exit\n";
        std::cout << "Enter your choice: ";
        std::cin >> choice;
        std::cin.ignore();
        switch (choice) {
            case 1: listFiles(); break;
            case 2: createDirectory(); break;
            case 3: changeDirectory(); break;
            case 4: std::cout << "Exiting program.\n"; return;
            default: std::cout << "Invalid choice. Try again.\n"; std::cin.get(); break;
        }
    }
}

int main() {
    mainMenu();
    return 0;
}
