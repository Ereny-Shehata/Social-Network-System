#pragma once
#include <bits/stdc++.h>
using namespace std;

class SocialNetwork {
private:
    unordered_map<string, vector<string> > adj;

    void dfsutil(string node, unordered_set<string> &vis, vector<string> &comp);

public:
    bool addUser(string &user);

    bool removeUser(string &u);

    bool addFriendship(string &u, string &v);

    bool removeFriendship(string &u, string &v);

    void showFriends(string &user);

    void exploreConnections(string &user);

    void showCommunities();

    bool save(string &file);

    bool load(string &file);

    void displayFile(string &file);

    vector<string> findConnectionPath(string &start, string &end);

    vector<pair<string, int> > suggestFriends(string &user);

    vector<string> mutualFriends(string &u, string &v);
};
