#ifndef SOCIALNET_HPP
#define SOCIALNET_HPP

#include <string>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <cctype>

#include "user.hpp"
#include "graphs.hpp"

using namespace std;

class SocialNet {
private:
    Graph graph;
    unordered_map<string, User*> users;
    unordered_map<string, string> originalNames;

public:
    SocialNet() {}

    ~SocialNet() {
        for (auto& p : users) delete p.second;
    }

    string toLow(string& s)   {
        string out;
        for (char c : s) out.push_back(tolower((unsigned char)c));
        return out;
    }

    bool addUser(string& username) {
        string lower = toLow(username);
        if (users.count(lower)) return false;

        users[lower] = new User(username);
        originalNames[lower] = username;
        graph.addVertex(lower);

        return true;
    }

    bool addFriendship(string& a, string& b) {
        string u1 = toLow(a);
        string u2 = toLow(b);
        return graph.addEdge(u1, u2);
    }

    vector<string> listFriends(string& username)   {
        string u = toLow(username);
        vector<string> out;

        if (!graph.hasVertex(u)) return out;

        for (auto& f : graph.neighbors(u)) {
            out.push_back(originalNames.at(f));
        }

        sort(out.begin(), out.end(), [&](string& a, string& b){
            return toLow(a) < toLow(b);
        });

        return out;
    }

    vector<string> suggestFriends(string& username, int N)   {
        string u = toLow(username);
        vector<string> out;

        if (!graph.hasVertex(u) || N == 0) return out;

          auto& direct = graph.neighborsSet(u);
        unordered_map<string, int> mutual;

        for (auto& friend1 : direct) {
            for (auto& cand : graph.neighborsSet(friend1)) {
                if (cand == u) continue;
                if (direct.count(cand)) continue;
                mutual[cand]++;
            }
        }

        vector<pair<string, int>> arr(mutual.begin(), mutual.end());

        sort(arr.begin(), arr.end(), [&](pair<string,int>& a, pair<string, int>& b){
            if (a.second != b.second) return a.second > b.second;
            return toLow(originalNames.at(a.first)) < toLow(originalNames.at(b.first));
        });

        for (auto& pr : arr) {
            if ((int)out.size() == N) break;
            out.push_back(originalNames.at(pr.first));
        }

        return out;
    }

    int degreesOfSeparation(string& a, string& b)   {
        return graph.shortestPathLength(toLow(a), toLow(b));
    }

    bool addPost(string& username, string& text) {
        string u = toLow(username);
        if (!users.count(u)) return false;
        users.at(u)->addPost(text);
        return true;
    }

    vector<Post> outputPosts(string& username, int N)   {
        string u = toLow(username);
        if (!users.count(u)) return {};
        return users.at(u)->getMostRecentPosts(N);
    }
};

#endif