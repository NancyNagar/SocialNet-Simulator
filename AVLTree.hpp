#ifndef AVL_HPP
#define AVL_HPP

#include <string>
#include <vector>
#include <climits>
#include <algorithm>

using namespace std;

struct Post {
    int id;
    string text;
};

class AVLNode {
public:
    Post post;
    AVLNode* left;
    AVLNode* right;
    int height;

    AVLNode( Post& p) : post(p), left(nullptr), right(nullptr), height(1) {}
};

class AVL {
private:
    AVLNode* root;

public:
    AVL() {
        root = nullptr;
    }

    ~AVL() {
        freeNode(root);
    }

    void freeNode(AVLNode* node) {
        if (!node) return;
        freeNode(node->left);
        freeNode(node->right);
        delete node;
    }

    int heightOf(AVLNode* n)  {
        return n ? n->height : 0;
    }

    void updateHeight(AVLNode* n) {
        if (n) {
            n->height = 1 + max(heightOf(n->left), heightOf(n->right));
        }
    }

    int balanceFactor(AVLNode* n)  {
        return n ? heightOf(n->left) - heightOf(n->right) : 0;
    }

    AVLNode* rotateRight(AVLNode* y) {
        AVLNode* x = y->left;
        AVLNode* T2 = x->right;

        x->right = y;
        y->left = T2;

        updateHeight(y);
        updateHeight(x);
        return x;
    }

    AVLNode* rotateLeft(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* T2 = y->left;

        y->left = x;
        x->right = T2;

        updateHeight(x);
        updateHeight(y);
        return y;
    }

    AVLNode* insertNode(AVLNode* node,  Post& p) {
        if (!node) return new AVLNode(p);

        if (p.id < node->post.id) {
            node->left = insertNode(node->left, p);
        }
        else if (p.id > node->post.id) {
            node->right = insertNode(node->right, p);
        }
        else {
            return node;
        }

        updateHeight(node);
        int bf = balanceFactor(node);

        if (bf > 1 && p.id < node->left->post.id) return rotateRight(node);
        if (bf < -1 && p.id > node->right->post.id) return rotateLeft(node);
        if (bf > 1 && p.id > node->left->post.id) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
        if (bf < -1 && p.id < node->right->post.id) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }
        return node;
    }

    void insert( Post& p) {
        root = insertNode(root, p);
    }

    void collectReverse(AVLNode* node, vector<Post>& out, int& remaining)  {
        if (!node || remaining == 0) return;

        collectReverse(node->right, out, remaining);

        if (remaining > 0) {
            out.push_back(node->post);
            remaining--;
        }

        collectReverse(node->left, out, remaining);
    }

    vector<Post> getMostRecent(int N)  {
        int remaining = (N == -1) ? INT_MAX : N;
        vector<Post> out;
        collectReverse(root, out, remaining);
        return out;
    }

    bool empty()  {
        return root == nullptr;
    }
};

#endif