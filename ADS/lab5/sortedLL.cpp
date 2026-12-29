#include <iostream>
#include <string>
using namespace std;

struct Patient {
    string name;
    int priority;
    Patient* next;
};

Patient* head = NULL;

// Insertion
void insertPatient(string name, int priority) {

    Patient* newNode = new Patient;
    newNode->name = name;
    newNode->priority = priority;
    newNode->next = NULL;

    
    if (head == NULL || priority < head->priority) {
        newNode->next = head;
        head = newNode;
        return;
    }

    Patient* temp = head;

    while (temp->next != NULL &&
           temp->next->priority <= priority) {
        temp = temp->next;
    }

    newNode->next = temp->next;
    temp->next = newNode;
}

void findHighestPriority() {

    if (head == NULL) {
        cout << "Queue is empty\n";
        return;
    }

    cout << "Highest Priority Patient: "
         << head->name
         << " (Priority " << head->priority << ")\n";
}

// Deletion
void deleteHighestPriority() {

    if (head == NULL) {
        cout << "Queue is empty\n";
        return;
    }

    Patient* temp = head;

    cout << "Patient treated: "
         << temp->name << endl;

    head = head->next;

    delete temp;
}


void display() {

    Patient* temp = head;

    while (temp != NULL) {
        cout << temp->name
             << " (" << temp->priority << ") -> ";

        temp = temp->next;
    }
    cout << "NULL\n";
}

int main() {

    // insertPatient("Rahul", 3);
    // insertPatient("Amit", 1);
    // insertPatient("Sneha", 2);
    // insertPatient("Priya", 1);
    cout << "Enter no of patients;";
    int n;
    cin >> n;
    for(int i = 0;i < n;i++){
        cout << "Enter name ";
    string name;
    cin >> name;
    int p;
    cin >> p;
    insertPatient(name,p);
    }
     
    cout << "Emergency Queue:\n";
    display();

    findHighestPriority();

    deleteHighestPriority();

    cout << "\nAfter deletion:\n";
    display();3

    deleteHighestPriority();
    cout << "\nAfter deletion:\n";
    display();

    return 0;
}