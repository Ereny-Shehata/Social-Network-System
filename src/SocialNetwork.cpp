#include "SocialNetwork.h"

bool SocialNetwork::addUser(string &user) {
    if (user.empty()) {
        cout << "[ERROR] Invalid username\n";
        return false;
    }
    if (adj.count(user)) {
        cout << "[ERROR] User already exists\n";
        return false;
    }
    adj[user] = {};
    return true;
}

bool SocialNetwork::addFriendship(string &u, string &v) {
    if (u.empty() || v.empty()) {
        cout << "[ERROR] Invalid username\n";
        return false;
    }

    if (u == v) {
        cout << "[ERROR] User cannot add themselves\n";
        return false;
    }
    if (!adj.count(u)) {
        adj[u] = {};
    }
    if (!adj.count(v)) {
        adj[v] = {};
    }

    if (find(adj[u].begin(), adj[u].end(), v) != adj[u].end()) {
        cout << "[ERROR] Friendship already exists\n";
        return false;
    }
    adj[u].push_back(v);
    adj[v].push_back(u);

    return true;
}

void SocialNetwork::showFriends(string &user) {
    if (user.empty()) {
        cout << "[ERROR] Invalid username\n";
        return;
    }
    if (!adj.count(user)) {
        cout << "[ERROR] User not found\n";
        return;
    }
    if (adj[user].empty()) {
        cout << "[INFO] No friends yet\n";
        return;
    }
    cout << "Friends of " << user << ":\n";
    for (auto &i: adj[user]) {
        cout << " - " << i << "\n";
    }
}

void SocialNetwork::exploreConnections(string &user) {
    if (user.empty()) {
        cout << "[ERROR] Invalid username\n";
        return;
    }
    if (!adj.count(user)) {
        cout << "[ERROR] User not found\n";
        return;
    }
    unordered_set<string> vis;
    queue<string> q;
    q.push(user);
    vis.insert(user);
    cout << "Connected users:\n";
    while (!q.empty()) {
        string s = q.front();
        q.pop();
        cout << " - " << s << "\n";
        for (auto &i: adj[s]) {
            if (!vis.count(i)) {
                q.push(i);
                vis.insert(i);
            }
        }
    }
}

vector<string> SocialNetwork::findConnectionPath(string &start, string &end) {
    unordered_map<string, string> parent;
    unordered_set<string> vis;
    queue<string> q;
    if (!adj.count(start) && !adj.count(end)) {
        cout << "[ERROR] Users not found\n";
        return {};
    }
    if (!adj.count(start)) {
        cout << "[ERROR] User " << start << " not found\n";
        return {};
    }
    if (!adj.count(end)) {
        cout << "[ERROR] User " << end << " not found\n";
        return {};
    }
    q.push(start);
    vis.insert(start);
    parent[start] = "";
    while (!q.empty()) {
        string s = q.front();
        q.pop();
        if (s == end)
            break;
        for (auto &i: adj[s]) {
            if (!vis.count(i)) {
                q.push(i);
                vis.insert(i);
                parent[i] = s;
            }
        }
    }
    vector<string> path;
    if (!parent.count(end)) {
        cout << "[INFO] No connection found\n";
        return {};
    }
    for (string v = end; v != ""; v = parent[v]) {
        path.push_back(v);
    }
    reverse(path.begin(), path.end());
    return path;
}

vector<pair<string, int> > SocialNetwork::suggestFriends(string &user) {
    if (user.empty()) {
        cout << "[ERROR] Invalid username\n";
        return {};
    }
    if (!adj.count(user)) {
        cout << "[ERROR] User not found\n";
        return {};
    }
    unordered_set<string> direct(adj[user].begin(), adj[user].end());
    unordered_map<string, int> score;
    for (auto &i: adj[user]) {
        for (auto &j: adj[i]) {
            if (j != user && !direct.count(j)) {
                score[j]++;
            }
        }
    }

    vector<pair<string, int> > res(score.begin(), score.end());
    sort(res.begin(), res.end(),
         [](auto &a, auto &b) {
             if (a.second != b.second)
                 return a.second > b.second;
             return a.first < b.first;
         });
    return res;
}

void SocialNetwork::dfsutil(string node, unordered_set<string> &vis, vector<string> &comp) {
    vis.insert(node);
    comp.push_back(node);
    for (auto &i: adj[node]) {
        if (!vis.count(i)) {
            dfsutil(i, vis, comp);
        }
    }
}

void SocialNetwork::showCommunities() {
    if (adj.empty()) {
        cout << "[INFO] Network is empty\n";
        return;
    }
    unordered_set<string> vis;
    int c = 1;
    for (auto &i: adj) {
        if (!vis.count(i.first)) {
            vector<string> comp;
            dfsutil(i.first, vis, comp);
            sort(comp.begin(), comp.end());
            cout << "Community " << c++ << ":\n";
            for (auto &j: comp) {
                cout << " - " << j << "\n";
            }
            cout << "\n";
        }
    }
}

vector<string> SocialNetwork::mutualFriends(string &u, string &v) {
    if (u.empty() || v.empty()) {
        cout << "[ERROR] Invalid username\n";
        return {};
    }
    if (!adj.count(u) || !adj.count(v)) {
        cout << "[ERROR] User not found\n";
        return {};
    }
    unordered_set<string> setU(adj[u].begin(), adj[u].end());
    vector<string> res;
    for (auto &x: adj[v]) {
        if (setU.count(x)) {
            res.push_back(x);
        }
    }
    return res;
}

bool SocialNetwork::removeFriendship(string &u, string &v) {
    if (u.empty() || v.empty()) {
        cout << "[ERROR] Invalid username\n";
        return false;
    }
    if (!adj.count(u) || !adj.count(v)) {
        cout << "[ERROR] User not found\n";
        return false;
    }
    bool found = false;
    for (auto &i: adj[u]) {
        if (i == v) {
            found = true;
            break;
        }
    }
    if (!found) {
        cout << "[ERROR] Friendship not found\n";
        return false;
    }
    adj[u].erase(remove(adj[u].begin(), adj[u].end(), v), adj[u].end());
    adj[v].erase(remove(adj[v].begin(), adj[v].end(), u), adj[v].end());
    return true;
}

bool SocialNetwork::removeUser(string &u) {
    if (u.empty()) {
        cout << "[ERROR] Invalid username\n";
        return false;
    }
    if (!adj.count(u)) {
        cout << "[ERROR] User not found\n";
        return false;
    }
    vector<string> friends = adj[u];
    for (auto &i: friends) {
        removeFriendship(u, i);
    }
    adj.erase(u);
    return true;
}

bool SocialNetwork::save(string &file) {
    if (file.empty()) {
        cout << "[ERROR] Invalid filename\n";
        return false;
    }
    if (file.find(".txt") == string::npos)
        file += ".txt";
    ofstream out(file);
    if (!out) {
        cout << "[ERROR] Failed to open file\n";
        return false;
    }
    set<pair<string, string> > seen;
    for (auto &p: adj) {
        string u = p.first;
        for (auto &v: p.second) {
            string a = u;
            string b = v;

            if (a > b)
                swap(a, b);

            if (!seen.count({a, b})) {
                out << a << " " << b << "\n";
                seen.insert({a, b});
            }
        }
    }
    return true;
}

bool SocialNetwork::load(string &file) {
    if (file.empty()) {
        cout << "[ERROR] Invalid filename\n";
        return false;
    }
    if (file.find(".txt") == string::npos)
        file += ".txt";

    ifstream in(file);
    if (!in) {
        cout << "[ERROR] File not found\n";
        return false;
    }
    adj.clear();
    string u, v;
    while (in >> u >> v) {
        addFriendship(u, v);
    }
    return true;
}

void SocialNetwork::displayFile(string &file) {
    ifstream in(file);
    if (!in) {
        cout << "[ERROR] Cannot open file\n";
        return;
    }
    string u, v;
    cout << "Saved Network:\n";
    while (in >> u >> v) {
        cout << u << " -> " << v << "\n";
    }
}
