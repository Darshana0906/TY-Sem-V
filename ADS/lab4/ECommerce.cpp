#include <iostream>
#include <algorithm>
using namespace std;

struct Node {
    int id;
    float price;
    string name;
    Node *left;
    Node *right;

    Node(string n,int i,float p) {
        name = n;
        id = i;
        price = p;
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
Node* insert(Node *root,string name, int id,float price) {

    // normal BST insertion
    if (root == nullptr)
        return new Node(name,id,price);

    if (id < root->id)
        root->left = insert(root->left,name,id,price);

    else if (id > root->id)
        root->right = insert(root->right,name,id,price);

    else
        return root;

    
    int balance = getBalance(root);

    // LL case
    if (balance > 1 && id < root->left->id)
        return rightRotate(root);

    // RR case
    if (balance < -1 && id > root->right->id)
        return leftRotate(root);

    // LR case
    if (balance > 1 && id > root->left->id) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RL case
    if (balance < -1 && id < root->right->id) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}
Node* deleteNode(Node *root, int id) {
    if (root == nullptr)
        return root;

    if (id < root->id)
        root->left = deleteNode(root->left, id);
    else if (id > root->id)
        root->right = deleteNode(root->right, id);
    else {
        if ((root->left == nullptr) || (root->right == nullptr)) {
            Node *temp = root->left ? root->left : root->right;

            if (temp == nullptr) {
                temp = root;
                root = nullptr;
            } else
                *root = *temp;

            delete temp;
        } else {
            Node *temp = root->right;
            while (temp->left != nullptr)
                temp = temp->left;

            root->id = temp->id;
            root->name = temp->name;
            root->price = temp->price;

            root->right = deleteNode(root->right, temp->id);
        }
    }

    if (root == nullptr)
        return root;

    int balance = getBalance(root);

    // LL case
    if (balance > 1 && getBalance(root->left) >= 0)
        return rightRotate(root);

    // RR case
    if (balance < -1 && getBalance(root->right) <= 0)
        return leftRotate(root);

    // LR case
    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RL case
    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}
Node* search(Node *root, int id) {
    if (root == nullptr || root->id == id)
        return root;

    if (id < root->id)
        return search(root->left, id);

    return search(root->right, id);
}
void inorder(Node *root) {
    if (root == nullptr)
        return;

    inorder(root->left);
    cout << root->id << " " << root->name << " " << root->price << endl;
    inorder(root->right);
}


int main() {

    Node *root = nullptr;
    while(true) {
        cout << "Enter product name (or 'exit' to finish): ";
        string name;
        cin >> name;
        if (name == "exit") {
            break;
        }

        cout << "Enter product ID: ";
        int id;
        cin >> id;

        cout << "Enter product price: ";
        float price;
        cin >> price;

        root = insert(root,name, id,price);
    }
    cout << "\nInorder Traversal:\n";
    inorder(root);
    cout << "Enter the ID of product you want to search : " ;
    int id;
    cin >> id;
    Node *result = search(root, id);
    if (result != nullptr) {
        cout << "Product found: " << result->name << " with price: " << result->price << endl;
    } else {
        cout << "Product not found." << endl;
    }
    cout << "Do you want to delete a product? (yes/no): ";
    string choice;
    cin >> choice;
    if (choice == "yes") {
        cout << "Enter the ID of product you want to delete: ";
        cin >> id;
        root = deleteNode(root, id);
        cout << "Product deleted. Updated Inorder Traversal:\n";
        inorder(root);
    }
    else {
        cout << "No product deleted." << endl;
    }
    return 0;
}