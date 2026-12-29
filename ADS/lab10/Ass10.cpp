#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct Delivery {
    int truckId;
    int priority;
    int deadline;
    int hubId;
};

class BinomialHeap {
private:
    struct Node {
        Delivery data;
        int degree;
        Node* parent;
        Node* child;
        Node* sibling;

        Node(Delivery d) {
            data = d;
            degree = 0;
            parent = nullptr;
            child = nullptr;
            sibling = nullptr;
        }
    };

    Node* head;

    // Higher priority comes first.
    // If priorities are equal, earlier deadline comes first.
    bool higherPriority(Delivery a, Delivery b) {
        if (a.priority != b.priority)
            return a.priority > b.priority;

        return a.deadline < b.deadline;
    }

    // Merge two root lists in increasing order of degree.
    Node* mergeRootLists(Node* h1, Node* h2) {
        if (!h1) return h2;
        if (!h2) return h1;

        Node* newHead = nullptr;
        Node* tail = nullptr;

        while (h1 && h2) {
            Node* selected;

            if (h1->degree <= h2->degree) {
                selected = h1;
                h1 = h1->sibling;
            } else {
                selected = h2;
                h2 = h2->sibling;
            }

            if (!newHead) {
                newHead = selected;
                tail = selected;
            } else {
                tail->sibling = selected;
                tail = selected;
            }
        }

        tail->sibling = h1 ? h1 : h2;

        return newHead;
    }

    // Make y a child of z.
    void linkTrees(Node* y, Node* z) {
        y->parent = z;
        y->sibling = z->child;
        z->child = y;
        z->degree++;
    }

    // Combine trees having the same degree.
    Node* unionHeaps(Node* h1, Node* h2) {
        Node* newHead = mergeRootLists(h1, h2);

        if (!newHead)
            return nullptr;

        Node* prev = nullptr;
        Node* curr = newHead;
        Node* next = curr->sibling;

        while (next) {
            
            if (curr->degree != next->degree ||
                (next->sibling &&
                 next->sibling->degree == curr->degree)) {

                prev = curr;
                curr = next;
            } else if (higherPriority(next->data, curr->data)) {
                
                if (prev)
                    prev->sibling = next;
                else
                    newHead = next;

                linkTrees(curr, next);
                curr = next;
            } else {
                
                curr->sibling = next->sibling;
                linkTrees(next, curr);
            }

            next = curr->sibling;
        }

        return newHead;
    }

   
    void displayTree(Node* root) {
        if (!root)
            return;

        cout << "Truck ID: " << root->data.truckId
             << " | Priority: " << root->data.priority
             << " | Deadline: " << root->data.deadline
             << " | Hub: " << root->data.hubId
             << " | Degree: " << root->degree << '\n';

        displayTree(root->child);
        displayTree(root->sibling);
    }

   
    void clearTree(Node* root) {
        if (!root)
            return;

        clearTree(root->child);
        clearTree(root->sibling);
        delete root;
    }

public:
    BinomialHeap() {
        head = nullptr;
    }

    ~BinomialHeap() {
        clearTree(head);
    }

    bool isEmpty() const {
        return head == nullptr;
    }

    void insert(Delivery d) {
        Node* newNode = new Node(d);
        head = unionHeaps(head, newNode);
    }

    bool extractMax(Delivery& result) {
        if (!head)
            return false;

        Node* maxNode = head;
        Node* maxPrev = nullptr;

        Node* prev = nullptr;
        Node* curr = head;

        while (curr) {
            if (higherPriority(curr->data, maxNode->data)) {
                maxNode = curr;
                maxPrev = prev;
            }

            prev = curr;
            curr = curr->sibling;
        }

        
        if (maxPrev)
            maxPrev->sibling = maxNode->sibling;
        else
            head = maxNode->sibling;

        
        Node* child = maxNode->child;
        Node* reversed = nullptr;

        while (child) {
            Node* next = child->sibling;

            child->sibling = reversed;
            child->parent = nullptr;

            reversed = child;
            child = next;
        }

        result = maxNode->data;

        maxNode->child = nullptr;
        maxNode->sibling = nullptr;
        delete maxNode;

       
        head = unionHeaps(head, reversed);

        return true;
    }

    
    void merge(BinomialHeap& other) {
        if (this == &other)
            return;

        head = unionHeaps(head, other.head);

        
        other.head = nullptr;
    }

    
    void display() {
        if (!head) {
            cout << "No deliveries in this queue.\n";
            return;
        }

        cout << "\nDELIVERY QUEUE\n";
        displayTree(head);
    }
};

int main() {
    BinomialHeap hub1;
    BinomialHeap hub2;

    hub1.insert({101, 5, 12, 1});
    hub1.insert({102, 8, 10, 1});
    hub1.insert({103, 3, 15, 1});

    hub2.insert({201, 7, 9, 2});
    hub2.insert({202, 8, 8, 2});
    hub2.insert({203, 4, 14, 2});

    cout << "HUB 1 QUEUE:";
    hub1.display();

    cout << "\nHUB 2 QUEUE:";
    hub2.display();

    cout << "\nMerging Hub 1 and Hub 2 queues...\n";
    hub1.merge(hub2);

    cout << "\nCOMBINED DELIVERY QUEUE:";
    hub1.display();

    Delivery next;

    cout << "\nDISPATCHING DELIVERIES\n";

    while (hub1.extractMax(next)) {
        cout << "Dispatching Truck " << next.truckId
             << " | Priority: " << next.priority
             << " | Deadline: " << next.deadline
             << " | Hub: " << next.hubId << '\n';
    }

    return 0;
}