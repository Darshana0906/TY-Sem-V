// //612415090 - Darshana Kulkarni TY CSE ADSL-2
// #include <bits/stdc++.h>
// using namespace std;

// struct Node {
//     int data;
//     Node* left;
//     Node* right;

//     Node(int value) {
//         data = value;
//         left = nullptr;
//         right = nullptr;
//     }
// };

// // Add
// Node* insert(Node* root, int value) {
//     if (root == nullptr)
//         return new Node(value);

//     if (value < root->data)
//         root->left = insert(root->left, value);

//     else if (value > root->data)
//         root->right = insert(root->right, value);

//     return root;
// }

// // Search
// bool search(Node* root, int value) {
//     if (root == nullptr)
//         return false;

//     if (root->data == value)
//         return true;

//     if (value < root->data)
//         return search(root->left, value);

//     return search(root->right, value);
// }

// // Finding maximum
// int findMax(Node* root) {
//     if (root == nullptr) {
//         cout << "Tree is empty\n";
//         return -1;
//     }

//     while (root->right != nullptr)
//         root = root->right;

//     return root->data;
// }

// // Level-wise printing
// void levelOrder(Node* root) {
//     if (root == nullptr)
//         return;

//     queue<Node*> q;
//     q.push(root);

//     while (!q.empty()) {

//         int levelSize = q.size();

//         while (levelSize--) {

//             Node* current = q.front();
//             q.pop();

//             cout << current->data << " ";

//             if (current->left != nullptr)
//                 q.push(current->left);

//             if (current->right != nullptr)
//                 q.push(current->right);
//         }

//         cout << endl;
//     }
// }

// // Recursive Preorder
// void preorderRecursive(Node* root) {
//     if (root == nullptr)
//         return;

//     cout << root->data << " ";
//     preorderRecursive(root->left);
//     preorderRecursive(root->right);
// }

// // Non-recursive Preorder
// void preorderNonRecursive(Node* root) {
//     if (root == nullptr)
//         return;

//     stack<Node*> s;
//     s.push(root);

//     while (!s.empty()) {

//         Node* current = s.top();
//         s.pop();

//         cout << current->data << " ";

//         // Push right first
//         // so that left is processed first
//         if (current->right != nullptr)
//             s.push(current->right);

//         if (current->left != nullptr)
//             s.push(current->left);
//     }
// }

// int main() {

//     Node* root = nullptr;

//     int values[] = {50, 30, 70, 20, 40, 60, 80};

//     for (int value : values)
//         root = insert(root, value);

//     cout << "Level-wise printing:\n";
//     levelOrder(root);

//     cout << "\nRecursive Preorder:\n";
//     preorderRecursive(root);

//     cout << "\n\nNon-recursive Preorder:\n";
//     preorderNonRecursive(root);

//     cout << "\n\nMaximum value: ";
//     cout << findMax(root);

//     int key = 40;

//     cout << "\n\nSearching for " << key << ": ";

//     if (search(root, key))
//         cout << "Found" << endl;
//     else
//         cout << "Not Found" << endl;

//     return 0;
// }







#include <bits/stdc++.h>

using namespace std;

struct Node {
    char data[50];
    Node* left;
    Node* right;

    Node(const char* value) {
        strcpy(data, value);
        left = nullptr;
        right = nullptr;
    }
};

//Add
Node* insert(Node* root, const char* value) {

    // Tree is empty
    if (root == nullptr)
        return new Node(value);

    if (strcmp(value, root->data) < 0)
        root->left = insert(root->left, value);

    else if (strcmp(value, root->data) > 0)
        root->right = insert(root->right, value);

    return root;
}

//search
bool search(Node* root, const char* value) {

    if (root == nullptr)
        return false;

    // Value found
    if (strcmp(value, root->data) == 0)
        return true;

    // Search in left subtree
    if (strcmp(value, root->data) < 0)
        return search(root->left, value);

    // Search in right subtree
    return search(root->right, value);
}

// Level-wise printing
void levelOrder(Node* root) {

    if (root == nullptr)
        return;

    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {

        int levelSize = q.size();

        while (levelSize--) {

            Node* current = q.front();
            q.pop();

            cout << current->data << " ";

            if (current->left != nullptr)
                q.push(current->left);

            if (current->right != nullptr)
                q.push(current->right);
        }

        cout << endl;
    }
}

// Recursive Preorder
void preorderRecursive(Node* root) {

    if (root == nullptr)
        return;

    cout << root->data << " ";

    preorderRecursive(root->left);

    preorderRecursive(root->right);
}

// Non-recursive Preorder
void preorderNonRecursive(Node* root) {

    if (root == nullptr)
        return;

    stack<Node*> s;

    s.push(root);

    while (!s.empty()) {

        Node* current = s.top();
        s.pop();

        cout << current->data << " ";

        // Push right first
        if (current->right != nullptr)
            s.push(current->right);

        // Push left second
        if (current->left != nullptr)
            s.push(current->left);
    }
}

int main() {

    Node* root = nullptr;

    const char* words[] = {
        "Mansi",
        "Arijit",
        "Bilal",
        "Ragini",
        "Gargi",
        "Pranjal",
        "Avneet",
        "Darshana"
    };

    int n = sizeof(words) / sizeof(words[0]);

    // Insert strings
    for (int i = 0; i < n; i++)
        root = insert(root, words[i]);

    cout << "Level-wise printing:\n";
    levelOrder(root);

    cout << "\nRecursive Preorder:\n";
    preorderRecursive(root);

    cout << "\n\nNon-recursive Preorder:\n";
    preorderNonRecursive(root);

    const char* key = "Darshana";

    cout << "\n\nSearching for " << key << ": ";

    if (search(root, key))
        cout << "Found"<< endl;
    else
        cout << "Not Found" << endl;
	
	
    return 0; 
}
