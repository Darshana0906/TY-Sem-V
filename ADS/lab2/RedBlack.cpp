//612415090 - Darshana Kulkarni TY CSE ADSL-2
#include <iostream>
#include <queue>
using namespace std;

enum Color {
    RED,
    BLACK
};

struct Node {
    int data;
    Color color;

    Node* left;
    Node* right;
    Node* parent;

    Node(int value) {
        data = value;
        color = RED;
        left = nullptr;
        right = nullptr;
        parent = nullptr;
    }
};

class RedBlackTree {

private:
    Node* root;

    // Left Rotation
    void leftRotate(Node* x) {

        Node* y = x->right;

        x->right = y->left;

        if (y->left != nullptr)
            y->left->parent = x;

        y->parent = x->parent;

        if (x->parent == nullptr)
            root = y;

        else if (x == x->parent->left)
            x->parent->left = y;

        else
            x->parent->right = y;

        y->left = x;
        x->parent = y;
    }

    // Right Rotation
    void rightRotate(Node* x) {

        Node* y = x->left;

        x->left = y->right;

        if (y->right != nullptr)
            y->right->parent = x;

        y->parent = x->parent;

        if (x->parent == nullptr)
            root = y;

        else if (x == x->parent->left)
            x->parent->left = y;

        else
            x->parent->right = y;

        y->right = x;
        x->parent = y;
    }

    // Fix violations after insertion
    void fixInsert(Node* z) {

        while (z != root && z->parent->color == RED) {

            Node* parent = z->parent;
            Node* grandparent = parent->parent;

            // Parent is left child
            if (parent == grandparent->left) {

                Node* uncle = grandparent->right;

                // Case 1: Uncle is RED
                if (uncle != nullptr && uncle->color == RED) {

                    parent->color = BLACK;
                    uncle->color = BLACK;
                    grandparent->color = RED;

                    z = grandparent;
                }

                else {

                    // Case 2: LR
                    if (z == parent->right) {

                        z = parent;
                        leftRotate(z);

                        parent = z->parent;
                        grandparent = parent->parent;
                    }

                    // Case 3: LL
                    parent->color = BLACK;
                    grandparent->color = RED;

                    rightRotate(grandparent);
                }
            }

            // Parent is right child
            else {

                Node* uncle = grandparent->left;

                // Case 1: Uncle is RED
                if (uncle != nullptr && uncle->color == RED) {

                    parent->color = BLACK;
                    uncle->color = BLACK;
                    grandparent->color = RED;

                    z = grandparent;
                }

                else {

                    // Case 2: RL
                    if (z == parent->left) {

                        z = parent;
                        rightRotate(z);

                        parent = z->parent;
                        grandparent = parent->parent;
                    }

                    // Case 3: RR
                    parent->color = BLACK;
                    grandparent->color = RED;

                    leftRotate(grandparent);
                }
            }
        }

        // Root must always be BLACK
        root->color = BLACK;
    }

public:

    RedBlackTree() {
        root = nullptr;
    }

    // Insert
    void insert(int value) {

        Node* newNode = new Node(value);

        // Empty tree
        if (root == nullptr) {
            root = newNode;
            root->color = BLACK;
            return;
        }

        // Normal BST insertion
        Node* current = root;
        Node* parent = nullptr;

        while (current != nullptr) {

            parent = current;

            if (value < current->data)
                current = current->left;

            else if (value > current->data)
                current = current->right;

            else {
                // Duplicate
                delete newNode;
                return;
            }
        }

        newNode->parent = parent;

        if (value < parent->data)
            parent->left = newNode;
        else
            parent->right = newNode;

        // Fix Red-Black violations
        fixInsert(newNode);
    }

    // Level Order Traversal
    void levelOrder() {

        if (root == nullptr) {
            cout << "Tree is empty\n";
            return;
        }

        queue<Node*> q;

        q.push(root);

        while (!q.empty()) {

            int levelSize = q.size();

            while (levelSize--) {

                Node* current = q.front();
                q.pop();

                cout << current->data;

                if (current->color == RED)
                    cout << "(R) ";
                else
                    cout << "(B) ";

                if (current->left != nullptr)
                    q.push(current->left);

                if (current->right != nullptr)
                    q.push(current->right);
            }

            cout << endl;
        }
    }
};

int main() {

    RedBlackTree tree;

    int values[] = {
        10, 20, 30, 15, 25, 5, 1
    };

    int n = sizeof(values) / sizeof(values[0]);

    for (int i = 0; i < n; i++) {
        tree.insert(values[i]);
    }

    cout << "Red-Black Tree (Level Order):\n";

    tree.levelOrder();

    return 0;
}