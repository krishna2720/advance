#include <iostream>
#include <cstdint>
using namespace std;

// Node structure
class Node {
public:
    int data;
    Node* both;

    Node(int val) {
        data = val;
        both = NULL;
    }
};

Node* XOR(Node* a, Node* b) {
    return (Node*)((uintptr_t)(a) ^ (uintptr_t)(b));
}

class XORLinkedList {
private:
    Node* head;
    Node* tail;

public:
    XORLinkedList() {
        head = NULL;
        tail = NULL;
    }

    void insertAtHead(int val) {
        Node* newNode = new Node(val);
        newNode->both = XOR(NULL, head);

        if (head != NULL) {
            Node* next = XOR(NULL, head->both);
            head->both = XOR(newNode, next);
        } else {
            tail = newNode;
        }

        head = newNode;
    }

    void insertAtTail(int val) {
        Node* newNode = new Node(val);
        newNode->both = XOR(tail, NULL);

        if (tail != NULL) {
            Node* prev = XOR(NULL, tail->both);
            tail->both = XOR(prev, newNode);
        } else {
            head = newNode;
        }

        tail = newNode;
    }

    void deleteFromHead() {
        if (head == NULL) {
            cout << "List is empty\n";
            return;
        }

        Node* next = XOR(NULL, head->both);

        if (next != NULL) {
            Node* nextNext = XOR(head, next->both);
            next->both = XOR(NULL, nextNext);
        } else {
            tail = NULL;
        }

        delete head;
        head = next;
    }

    void deleteFromTail() {
        if (tail == NULL) {
            cout << "List is empty\n";
            return;
        }

        Node* prev = XOR(NULL, tail->both);

        if (prev != NULL) {
            Node* prevPrev = XOR(tail, prev->both);
            prev->both = XOR(prevPrev, NULL);
        } else {
            head = NULL;
        }

        delete tail;
        tail = prev;
    }

    void display() {
        if (head == NULL) {
            cout << "List is empty\n";
            return;
        }

        Node* curr = head;
        Node* prev = NULL;
        Node* next;

        cout << "Forward: ";

        while (curr != NULL) {
            cout << curr->data << " ";
            next = XOR(prev, curr->both);
            prev = curr;
            curr = next;
        }

        cout << endl;
    }

    void displayReverse() {
        if (tail == NULL) {
            cout << "List is empty\n";
            return;
        }

        Node* curr = tail;
        Node* next = NULL;
        Node* prev;

        cout << "Reverse: ";

        while (curr != NULL) {
            cout << curr->data << " ";
            prev = XOR(next, curr->both);
            next = curr;
            curr = prev;
        }

        cout << endl;
    }

    void search(int key) {
        if (head == NULL) {
            cout << "List is empty\n";
            return;
        }

        Node* curr = head;
        Node* prev = NULL;
        Node* next;
        int pos = 1;
        bool found = false;

        while (curr != NULL) {
            if (curr->data == key) {
                cout << "Element found at position: " << pos << endl;
                found = true;
            }

            next = XOR(prev, curr->both);
            prev = curr;
            curr = next;
            pos++;
        }

        if (!found) {
            cout << "Element not found\n";
        }
    }
};

int main() {
    XORLinkedList list;
    int choice, val;

    do {
        cout << "\n--- XOR Linked List Menu ---\n";
        cout << "1. Insert at Head\n";
        cout << "2. Insert at Tail\n";
        cout << "3. Delete from Head\n";
        cout << "4. Delete from Tail\n";
        cout << "5. Display Forward\n";
        cout << "6. Display Reverse\n";  
        cout << "7. Search Element\n";    
        cout << "8. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                cin >> val;
                list.insertAtHead(val);
                break;

            case 2:
                cout << "Enter value: ";
                cin >> val;
                list.insertAtTail(val);
                break;

            case 3:
                list.deleteFromHead();
                break;

            case 4:
                list.deleteFromTail();
                break;

            case 5:
                list.display();
                break;

            case 6:
                list.displayReverse();
                break;

            case 7:
                cout << "Enter element to search: ";
                cin >> val;
                list.search(val);
                break;

            case 8:
                cout << "Exiting...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 8);

    return 0;
}