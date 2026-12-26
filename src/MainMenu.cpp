// Author: Hatice Tugba Bayraktar
// Date: 25.12.2026
#include "MainMenu.h"
#include "Department.h"
#include "User.h"
#include "Exceptions.h"
#include "InputHelper.h"
#include <iostream>

MainMenu::MainMenu(Department& dept) : dept(dept) {}

void MainMenu::run() {
    std::cout << "=== " << dept.getName() << " - Course Registration and Grading System ===\n";
    while (true) {
        std::cout << "\nMain Menu\n"
                  << "1. Login\n"
                  << "2. List courses\n"
                  << "3. Quit\n";
        int choice = InputHelper::readInt("Choose one: ");
        try {
            switch (choice) {
                case 1:
                    login();
                    break;
                case 2:
                    dept.listCourses();
                    break;
                case 3:
                    std::cout << "Goodbye.\n";
                    return;
                default:
                    std::cout << "Invalid choice. Please choose 1-3.\n";
            }
        } catch (const SystemException& e) {
            std::cout << "Error: " << e.what() << '\n';
        }
    }
}

void MainMenu::login() {
    std::string username = InputHelper::readLine("Enter the username: ");
    std::string password = InputHelper::readLine("Enter the password: ");
    User* user = dept.login(username, password);
    std::cout << "Welcome, " << user->getName() << " (" << user->getRole() << ")\n";
    user->showMenu(dept);
}
