// Author: Hatice Tugba Bayraktar
// Date: 25.12.2026
#ifndef MAINMENU_H
#define MAINMENU_H

class Department;

class MainMenu {
private:
    Department& dept;
    void login();
public:
    explicit MainMenu(Department& dept);
    void run();
};

#endif
