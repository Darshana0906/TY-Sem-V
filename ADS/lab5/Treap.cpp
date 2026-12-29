#include <iostream>
using namespace std;
struct Node {
    int id; // Task ID (BST key)
    int priority; // Task priority
    Node *left, *right;
    Node(int i, int p) {
    id = i;
    priority = p;
    left = right = NULL;
    }
};
// Right rotation
Node* rotateRight(Node* root) {
    Node* x = root->left;
    root->left = x->right;
    x->right = root;
    return x;
}
// Left rotation
Node* rotateLeft(Node* root) {
    Node* x = root->right;
    root->right = x->left;
    x->left = root;
    return x;
}
// Insert task into Treap
Node* insert(Node* root, int id, int priority) {
// Normal BST insertion
    if (root == NULL)
    return new Node(id, priority);
    if (id < root->id) {
    root->left = insert(root->left, id, priority);
    // Maintain max-heap property
    if (root->left->priority > root->priority)
    root = rotateRight(root);
    }
    else if (id > root->id) {
    root->right = insert(root->right, id, priority);
    // Maintain max-heap property
    if (root->right->priority > root->priority)
    root = rotateLeft(root);
    }
    return root;
}
// Find highest-priority task
Node* getHighestPriority(Node* root) {
    if (root == NULL)
    return NULL;
    //since it is max heap root has highest priority
    return root;
}
// Inorder traversal
void inorder(Node* root) {
    if (root == NULL)
    return;
    inorder(root->left);
    cout << "Task ID: " << root->id
    << ", Priority: " << root->priority << endl;
    inorder(root->right);
}
int main() {
    Node* root = NULL;
    int n;
    cout << "Enter number of tasks: ";
    cin >> n;
    cout << "Enter Task ID and Priority:\n";
    for (int i = 0; i < n; i++) {
        int id, priority;
        cin >> id >> priority;
        root = insert(root, id, priority);
    }
    cout << "\nTasks in BST order:\n";
    inorder(root);
    Node* highest = getHighestPriority(root);
    if (highest != NULL) {
        cout << "\nNext task to be completed:\n";
        cout << "Task ID: " << highest->id << endl;
        cout << "Priority: " << highest->priority << endl;
    }
    return 0;
}