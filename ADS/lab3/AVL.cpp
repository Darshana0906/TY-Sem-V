#include <iostream>
#include <algorithm>
using namespace std;

struct Node {
    string month;
    Node *left;
    Node *right;

    Node(string m) {
        month = m;
        left = right = nullptr;
    }
};

// calculate height recursively
int getHeight(Node *root) {
    if (root == nullptr)
        return 0;

    return 1 + max(getHeight(root->left),
                   getHeight(root->right));
}

// calculate balance factor
int getBalance(Node *root) {
    if (root == nullptr)
        return 0;

    return getHeight(root->left) - getHeight(root->right);
}

// right rotation
Node* rightRotate(Node *y) {
    Node *x = y->left;
    Node *T2 = x->right;

    x->right = y;
    y->left = T2;

    return x;
}

// left rotation
Node* leftRotate(Node *x) {
    Node *y = x->right;
    Node *T2 = y->left;

    y->left = x;
    x->right = T2;

    return y;
}

// AVL Insertion
Node* insert(Node *root, string month) {

    // normal BST insertion
    if (root == nullptr)
        return new Node(month);

    if (month < root->month)
        root->left = insert(root->left, month);

    else if (month > root->month)
        root->right = insert(root->right, month);

    else
        return root;

    
    int balance = getBalance(root);

    // LL case
    if (balance > 1 && month < root->left->month)
        return rightRotate(root);

    // RR case
    if (balance < -1 && month > root->right->month)
        return leftRotate(root);

    // LR case
    if (balance > 1 && month > root->left->month) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RL case
    if (balance < -1 && month < root->right->month) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

void inorder(Node *root) {
    if (root == nullptr)
        return;

    inorder(root->left);
    cout << root->month << " ";
    inorder(root->right);
}


int main() {

    Node *root = nullptr;

    string months[] = {
        "January", "February", "March", "April", "May", "June",
        "July", "August", "September", "October", "November", "December"
    };

    int n = sizeof(months) / sizeof(months[0]);

    for (int i = 0; i < n; i++)
        root = insert(root, months[i]);


    cout << "\nInorder Traversal:\n";
    inorder(root);

    cout << endl;

    return 0;
}