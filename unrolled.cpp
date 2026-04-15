#include <iostream>
using namespace std;

const int nodeCapacity = 4;

struct Node {
    int numElements;
    int elements[nodeCapacity];
    Node* next;

    Node() {
        numElements = 0;
        next = nullptr;
    }
};

class UnrolledLinkedList {
    Node* head;

public:
    UnrolledLinkedList() { head = nullptr; }

    void insert(int value) {
        if (head == nullptr) {
            head = new Node();
            head->elements[0] = value;
            head->numElements = 1;
            return;
        }

        Node* temp = head;
        while (temp->next != nullptr) {
            temp = temp->next;
        }

        if (temp->numElements < nodeCapacity) {
            temp->elements[temp->numElements] = value;
            temp->numElements++;
        } else {
            Node* newNode = new Node();
            newNode->elements[0] = value;
            newNode->numElements = 1;
            temp->next = newNode;
        }
    }

    void display() {
        Node* temp = head;
        while (temp != nullptr) {
            for (int i = 0; i < temp->numElements; i++) {
                cout << temp->elements[i] << " ";
            }
            cout << " | ";
            temp = temp->next;
        }
        cout << "NULL" << endl;
    }
};

int main() {
    UnrolledLinkedList ull;
    ull.insert(10);
    ull.insert(20);
    ull.insert(30);
    ull.insert(40);
    ull.insert(50);
    ull.insert(60);

    ull.display();
    return 0;
}
