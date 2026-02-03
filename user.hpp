#ifndef USER_HPP
#define USER_HPP

#include <string>
#include <unordered_set>
#include <vector>
#include "AVLTree.hpp"

using namespace std;

class User {
private:
    string originalName;
    unordered_set<string> friends;
    AVL posts;
    int nextPostId;

public:
    User() = delete;

    User( string& name) {
        originalName = name;
        nextPostId = 1;
    }

    string getOriginalName()  {
        return originalName;
    }

    void addFriend( string& lowerUsername) {
        friends.insert(lowerUsername);
    }

    bool isFriendWith( string& lowerUsername)  {
        return friends.find(lowerUsername) != friends.end();
    }

     unordered_set<string>& getFriends()  {
        return friends;
    }

    void addPost( string& content) {
        Post p;
        p.id = nextPostId++;
        p.text = content;
        posts.insert(p);
    }

    vector<Post> getMostRecentPosts(int N)  {
        return posts.getMostRecent(N);
    }

    bool hasNoPosts()  {
        return posts.empty();
    }
};

#endif