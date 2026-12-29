#include <iostream>
#include <cstdlib>
using namespace std;

class MaxHeap {
    int *arr;
    int size;
    int capacity;

public:
    
    MaxHeap() {
        size = 0;
        capacity = 1;
        arr = new int[capacity];
    }

    void insert(int value) {

        // Double capacity if heap is full
        if (size == capacity) {
            capacity = capacity * 2;

            int *newArr = new int[capacity];

            // Copy old elements
            for (int i = 0; i < size; i++)
                newArr[i] = arr[i];

            delete[] arr;
            arr = newArr;
        }

        
        int i = size;
        arr[size++] = value;

        // Heapify Up
        while (i > 0) {
            int parent = (i - 1) / 2;

            if (arr[i] > arr[parent]) {
                swap(arr[i], arr[parent]);
                i = parent;
            }
            else {
                break;
            }
        }
    }

    
    int deleteMax() {

        if (size == 0) {
            cout << "Heap is empty!" << endl;
            return -1;
        }

        int maxElement = arr[0];

        // Move last element to root
        arr[0] = arr[size - 1];
        size--;

        // Heapify Down
        int i = 0;

        while (true) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int largest = i;

            if (left < size && arr[left] > arr[largest])
                largest = left;

            if (right < size && arr[right] > arr[largest])
                largest = right;

            if (largest != i) {
                swap(arr[i], arr[largest]);
                i = largest;
            }
            else {
                break;
            }
        }

        return maxElement;
    }


    void display() {
        for (int i = 0; i < size; i++)
            cout << arr[i] << " ";

        cout << endl;
    }

    ~MaxHeap() {
        delete[] arr;
    }

    void inorder(int i) {
        if (i >= size)
            return;
    
        inorder(2 * i + 1);      // Left subtree
        cout << arr[i] << " ";   // Root
        inorder(2 * i + 2);      // Right subtree
        cout << endl;
    }
    void levelOrder() {
        int index = 0;
        int count = 1;
    
        while (index < size) {
    
            for (int i = 0; i < count && index < size; i++) {
                cout << arr[index] << " ";
                index++;
            }
    
            cout << endl;
            count = count * 2;
        }
    }
};

int main() {

    MaxHeap heap;

    heap.insert(50);
    heap.insert(30);
    heap.insert(70);
    heap.insert(20);
    heap.insert(40);
    heap.insert(80);

    cout << "Max Heap: ";
    heap.display();
    heap.levelOrder();
    cout << "Deleted element: "
         << heap.deleteMax() << endl;

    cout << "Heap after deletion: ";
    heap.display();

    heap.levelOrder();

    return 0;
}