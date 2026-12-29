#include <iostream>
using namespace std;

struct Node
{
    int key;
    int degree;

    Node *parent;
    Node *child;
    Node *sibling;

    Node(int k)
    {
        key = k;
        degree = 0;
        parent = NULL;
        child = NULL;
        sibling = NULL;
    }
};

class BinomialHeap
{
public:
    Node *head;

    BinomialHeap()
    {
        head = NULL;
    }

    void createHeap()
    {
        head = NULL;
    }    
    Node* linkTrees(Node *a, Node *b)
    {
        // Smaller key becomes parent
        if (a->key > b->key)
            swap(a, b);

        // b becomes child of a
        b->parent = a;
        b->sibling = a->child;
        a->child = b;

        a->degree++;

        return a;
    }

    Node* mergeHeaps(Node *h1, Node *h2)
    {
        if (h1 == NULL)
            return h2;

        if (h2 == NULL)
            return h1;

        Node *head = NULL;
        Node *tail = NULL;

        while (h1 != NULL && h2 != NULL)
        {
            Node *temp;

            if (h1->degree <= h2->degree)
            {
                temp = h1;
                h1 = h1->sibling;
            }
            else
            {
                temp = h2;
                h2 = h2->sibling;
            }

            temp->sibling = NULL;

            if (head == NULL)
            {
                head = temp;
                tail = temp;
            }
            else
            {
                tail->sibling = temp;
                tail = temp;
            }
        }

        if (h1 != NULL)
            tail->sibling = h1;

        if (h2 != NULL)
            tail->sibling = h2;

        return head;
    }

    void unionHeap(BinomialHeap &other)
    {
        Node *newHead = mergeHeaps(head, other.head);

        if (newHead == NULL)
        {
            head = NULL;
            return;
        }

        Node *prev = NULL;
        Node *curr = newHead;
        Node *next = curr->sibling;

        while (next != NULL)
        {
            // Case 1 and Case 2:
            // Degrees are different
            if (curr->degree != next->degree ||
                (next->sibling != NULL &&
                 next->sibling->degree == curr->degree))
            {
                prev = curr;
                curr = next;
            }

            // curr and next have same degree
            else if (curr->key <= next->key)
            {
                // next becomes child of curr

                curr->sibling = next->sibling;

                linkTrees(curr, next);
            }

            else
            {
                // curr becomes child of next

                if (prev == NULL)
                    newHead = next;
                else
                    prev->sibling = next;

                linkTrees(next, curr);

                curr = next;
            }

            next = curr->sibling;
        }

        head = newHead;
    }

    void insert(int key)
    {
        BinomialHeap temp;

        temp.head = new Node(key);

        unionHeap(temp);
    }

    Node* findMinimum()
    {
        if (head == NULL)
            return NULL;

        Node *minNode = head;
        Node *temp = head->sibling;

        while (temp != NULL)
        {
            if (temp->key < minNode->key)
                minNode = temp;

            temp = temp->sibling;
        }

        return minNode;
    }

    int extractMinimum()
    {
        if (head == NULL)
        {
            cout << "Heap is empty\n";
            return -1;
        }

        // Find minimum node
        Node *minNode = head;
        Node *minPrev = NULL;

        Node *prev = NULL;
        Node *curr = head;

        while (curr != NULL)
        {
            if (curr->key < minNode->key)
            {
                minNode = curr;
                minPrev = prev;
            }

            prev = curr;
            curr = curr->sibling;
        }

        // Remove minNode from root list
        if (minPrev == NULL)
            head = minNode->sibling;
        else
            minPrev->sibling = minNode->sibling;

        // Take children of minNode
        Node *child = minNode->child;
        Node *reversed = NULL;

        while (child != NULL)
        {
            Node *next = child->sibling;

            child->parent = NULL;
            child->sibling = reversed;

            reversed = child;
            child = next;
        }

        // Create heap containing children
        BinomialHeap temp;
        temp.head = reversed;

        // Union remaining heap with children heap
        unionHeap(temp);

        int ans = minNode->key;

        delete minNode;

        return ans;
    }

    void decreaseKey(Node *x, int newKey)
    {
        if (x == NULL)
            return;

        if (newKey > x->key)
        {
            cout << "New key must be smaller\n";
            return;
        }

        x->key = newKey;

        Node *current = x;
        Node *parent = current->parent;

        while (parent != NULL &&
               current->key < parent->key)
        {
            swap(current->key, parent->key);

            current = parent;
            parent = current->parent;
        }
    }

    Node* search(Node *root, int key)
    {
        if (root == NULL)
            return NULL;

        if (root->key == key)
            return root;

        Node *ans = search(root->child, key);

        if (ans != NULL)
            return ans;

        return search(root->sibling, key);
    }

    Node* search(int key)
    {
        return search(head, key);
    }
    void deleteKey(int key)
    {
        Node *x = search(key);

        if (x == NULL)
        {
            cout << "Key not found\n";
            return;
        }

        decreaseKey(x, -1000000000);

        extractMinimum();
    }

    void displayTree(Node *root, int level)
    {
        if (root == NULL)
            return;

        for (int i = 0; i < level; i++)
            cout << "    ";

        cout << root->key
             << " (B" << root->degree << ")"
             << endl;

        displayTree(root->child, level + 1);
        displayTree(root->sibling, level);
    }

    void display()
    {
        if (head == NULL)
        {
            cout << "Heap is empty\n";
            return;
        }

        cout << "\nBinomial Heap:\n";

        Node *temp = head;

        while (temp != NULL)
        {
            cout << "\nBinomial Tree B"
                 << temp->degree << ":\n";

            displayTree(temp, 0);

            temp = temp->sibling;
        }
    }
};

int main()
{
    BinomialHeap H1;
    BinomialHeap H2;

    H1.createHeap();

    int n;

    cout << "Enter number of keys: ";
    cin >> n;

    cout << "Enter keys:\n";

    for (int i = 0; i < n; i++)
    {
        int x;
        cin >> x;

        H1.insert(x);
    }

    H1.display();

    Node *minNode = H1.findMinimum();

    if (minNode != NULL)
        cout << "\nMinimum = "
             << minNode->key << endl;


    int x;

    cout << "\nEnter key to insert: ";
    cin >> x;

    H1.insert(x);

    H1.display();

    cout << "\nExtracted Minimum = "
         << H1.extractMinimum() << endl;

    H1.display();

    int oldKey, newKey;

    cout << "\nEnter key to decrease: ";
    cin >> oldKey;

    cout << "Enter new smaller key: ";
    cin >> newKey;

    Node *node = H1.search(oldKey);

    if (node != NULL)
    {
        H1.decreaseKey(node, newKey);
        cout << "Key decreased successfully.\n";
    }
    else
    {
        cout << "Key not found.\n";
    }

    H1.display();

    cout << "\nEnter key to delete: ";
    cin >> x;

    H1.deleteKey(x);

    H1.display();

    cout << "\nEnter number of keys for second heap: ";
    cin >> n;

    cout << "Enter keys:\n";

    for (int i = 0; i < n; i++)
    {
        cin >> x;
        H2.insert(x);
    }

    cout << "\nSecond Heap:";
    H2.display();

    H1.unionHeap(H2);

    cout << "\nAfter Union:";
    H1.display();

    return 0;
}