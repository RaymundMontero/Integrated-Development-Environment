#include <iostream>
#include <string>
#include <filesystem>

namespace fs = std::filesystem;

void listFiles() {
    fs::path currentPath = fs::current_path();
    std::cout << "Files in directory: " << currentPath << std::endl;
    for (const auto& entry : fs::directory_iterator(currentPath)) {
        std::cout << entry.path().filename() << std::endl;
    }
}
void createDirectory() {
    std::string dirName;
    std::cout << "Enter the name of the new directory: ";
    std::cin >> dirName;
    try {
        if (fs::create_directory(dirName)) {
            std::cout << "Directory created successfully." << std::endl;
        } else {
            std::cout << "Failed to create directory." << std::endl;
        }
    } catch (const std::exception& e) {
        std::cerr << "Error creating directory: " << e.what() << std::endl;
    }
}

void changeDirectory() {
    std::string dirName;
    std::cout << "Enter the name of the directory to change to: ";
    std::cin >> dirName;
    try {
        fs::path newPath = fs::current_path() / dirName;
        if (fs::exists(newPath) && fs::is_directory(newPath)) {
            fs::current_path(newPath);
            std::cout << "Changed directory to: " << fs::current_path() << std::endl;
        } else {
            std::cout << "Directory not found." << std::endl;
        }
    } catch (const std::exception& e) {
        std::cerr << "Error changing directory: " << e.what() << std::endl;
    }
}

int main() {
    int choice;
    do {
        std::cout << "\nMain Menu" << std::endl;
        std::cout << "[1] List Files" << std::endl;
        std::cout << "[2] Create Directory" << std::endl;
        std::cout << "[3] Change Directory" << std::endl;
        std::cout << "[4] Exit" << std::endl;
        std::cout << "Enter your choice: ";
        std::cin >> choice;

        switch (choice) {
            case 1:
                listFiles();
                break;
            case 2:
                createDirectory();
                break;
            case 3:
                changeDirectory();
                break;
            case 4:
                std::cout << "Exiting program." << std::endl;
                break;
            default:
                std::cout << "Invalid choice. Please try again." << std::endl;
        }
    } while (choice != 4);

    return 0;
}
