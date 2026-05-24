#pragma once
#include "SocialNetwork.h"

class App {
private:
    SocialNetwork sn;

public:
    void showMenu();
    string readString(const string &msg);
    void clearScreen();
    void run();
};
