#include "App.h"
#include "SocialNetwork.h"
#include <iostream>
#include <thread>
#include <chrono>
using namespace std;

void App::showMenu() {
    cout << "\n";
    cout << "====================================\n";
    cout << "        SOCIAL NETWORK SYSTEM       \n";
    cout << "====================================\n";
    cout << " 1. Create User\n";
    cout << " 2. Add Friendship\n";
    cout << " 3. View Friends\n";
    cout << " 4. Explore Network\n";
    cout << " 5. Find Connection Path\n";
    cout << " 6. Show Communities\n";
    cout << " 7. Suggest Friends\n";
    cout << " 8. Mutual Friends\n";
    cout << " 9. Remove Friendship\n";
    cout << "10. Remove User\n";
    cout << "11. Save Network\n";
    cout << "12. Load Network\n";
    cout << "13. Display Saved File\n";
    cout << "14. Show Menu again\n";
    cout << " 0. Exit\n";
    cout << "====================================\n";
}

string App::readString(const string &msg) {
    string s;
    cout << msg;
    cin >> s;
    return s;
}

void App::clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void App::run() {
    int choice;
    clearScreen();
    showMenu();
    do {
        cout << "\nEnter choice: ";
        while (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "[ERROR] Invalid input. Enter a number: ";
        }
        clearScreen();
        switch (choice) {
            case 1: {
                string user = readString("Enter username: ");
                if (sn.addUser(user)) {
                    cout << "[SUCCESS] User created successfully!\n";
                }
                break;
            }

            case 2: {
                string u = readString("User 1: ");
                string v = readString("User 2: ");
                if (sn.addFriendship(u, v)) {
                    cout << "[SUCCESS] Friendship added!\n";
                }
                break;
            }

            case 3: {
                string user = readString("Enter user: ");
                sn.showFriends(user);
                break;
            }

            case 4: {
                string user = readString("Enter user: ");
                sn.exploreConnections(user);
                break;
            }

            case 5: {
                string u = readString("Start user: ");
                string v = readString("End user: ");
                auto path = sn.findConnectionPath(u, v);
                if (!path.empty()) {
                    cout << "Connection path: ";
                    for (int i = 0; i < path.size(); i++) {
                        cout << path[i];
                        if (i + 1 < path.size())
                            cout << " -> ";
                    }
                    cout << "\n";
                }
                break;
            }

            case 6: {
                sn.showCommunities();
                break;
            }

            case 7: {
                string user = readString("Enter user: ");
                auto res = sn.suggestFriends(user);
                if (res.empty()) {
                    cout << "[INFO] No suggestions available\n";
                } else {
                    cout << "Suggested Friends:\n";

                    for (auto &p: res) {
                        cout << " - "
                                << p.first
                                << " (" << p.second
                                << " mutual friends)\n";
                    }
                }
                break;
            }

            case 8: {
                string u = readString("User 1: ");
                string v = readString("User 2: ");
                auto res = sn.mutualFriends(u, v);
                if (res.empty()) {
                    cout << "[INFO] No mutual friends\n";
                } else {
                    cout << "Mutual Friends:\n";
                    for (auto &x: res) {
                        cout << " - " << x << "\n";
                    }
                }
                break;
            }

            case 9: {
                string u = readString("User 1: ");
                string v = readString("User 2: ");
                if (sn.removeFriendship(u, v)) {
                    cout << "[SUCCESS] Friendship removed!\n";
                }
                break;
            }

            case 10: {
                string user = readString("Enter user: ");
                if (sn.removeUser(user)) {
                    cout << "[SUCCESS] User removed successfully!\n";
                }
                break;
            }

            case 11: {
                string file = readString("Enter filename: ");
                if (sn.save(file)) {
                    cout << "[SUCCESS] Saved successfully!\n";
                }
                break;
            }

            case 12: {
                string file = readString("Enter filename: ");
                if (sn.load(file)) {
                    cout << "[SUCCESS] Loaded successfully!\n";
                }
                break;
            }
            case 13: {
                string file = readString("Enter filename: ");
                sn.displayFile(file);
                break;
            }
            case 14: {
                clearScreen();
                showMenu();
                break;
            }
            case 0:
                cout << "Goodbye 👋\n";
                break;

            default:
                cout << "[ERROR] Invalid choice!\n";
        }
    } while (choice != 0);
}
