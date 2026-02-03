#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "SocialNet.hpp"

using namespace std;

int main() {
    SocialNet net;
    string line;

    while (getline(cin, line)) {
        istringstream iss(line);
        string command;
        iss >> command;

        if (command.empty()) continue;

        if (command == "ADD_USER") {
            string username;
            iss >> username;
            if (!net.addUser(username)) cout << "Username already exists!";
        }

        else if (command == "ADD_FRIEND") {
            string u1, u2;
            iss >> u1 >> u2;
            net.addFriendship(u1, u2);
        }

        else if (command == "LIST_FRIENDS") {
            string username;
            iss >> username;

            vector<string> friends = net.listFriends(username);
            cout << "Friends of " << username << " are :" << "\n";
            for (const auto& f : friends) {
                cout << f << "\n";
            }
            cout << "\n";
        }

        else if (command == "SUGGEST_FRIENDS") {
            string username;
            int k;
            iss >> username >> k;
            cout << "Suggested Friends for " << username << " are :" << "\n";
            vector<string> sug = net.suggestFriends(username, k);
            for (const auto& s : sug) {
                cout << s << "\n";
            }
            cout << "\n";
        }

        else if (command == "DEGREE_OF_SEPARATION") {
            string u1, u2;
            iss >> u1 >> u2;
            cout << "Distance between " << u1<<" and "<<u2 << " is " << net.degreesOfSeparation(u1, u2) << "\n";
            cout << "\n";
        }


        else if (command == "ADD_POST") {
            string username;
            iss >> username;

            string content;
            getline(iss, content);

            size_t q1 = content.find('"');
            size_t q2 = content.rfind('"');

            if (q1 != string::npos && q2 != string::npos && q2 > q1) {
                string text = content.substr(q1 + 1, q2 - q1 - 1);
                net.addPost(username, text);
            }
        }

        else if (command == "OUTPUT_POSTS") {
            string username;
            long long n;
            iss >> username >> n;

            vector<Post> posts = net.outputPosts(username, n);
            cout << "Recent posts of " << username << " are :" << "\n";
            for (const auto& p : posts) {
                cout << p.text << "\n";
            }
            cout << "\n";
        }

        else if (command == "EXIT") {
            break;
        }

        else {
            cout << "Unknown command\n";
        }
    }

    return 0;
}