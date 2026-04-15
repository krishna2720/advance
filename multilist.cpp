#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Node {
    string name;
    int age;
    Node* nextName;
    Node* nextAge;

    Node(string n, int a) : name(n), age(a), nextName(nullptr), nextAge(nullptr) {}
};

class MultiList {
    Node *headName, *headAge;

public:
    MultiList() : headName(nullptr), headAge(nullptr) {}

    void insert(string name, int age) {
        Node* newNode = new Node(name, age);

        if (!headName || newNode->name < headName->name) {
            newNode->nextName = headName;
            headName = newNode;
        } else {
            Node* curr = headName;
            while (curr->nextName && curr->nextName->name < newNode->name)
                curr = curr->nextName;
            newNode->nextName = curr->nextName;
            curr->nextName = newNode;
        }

        if (!headAge || newNode->age < headAge->age) {
            newNode->nextAge = headAge;
            headAge = newNode;
        } else {
            Node* curr = headAge;
            while (curr->nextAge && curr->nextAge->age < newNode->age)
                curr = curr->nextAge;
            newNode->nextAge = curr->nextAge;
            curr->nextAge = newNode;
        }
    }

    void displayByName() {
        Node* curr = headName;
        while (curr) {
            cout << "(" << curr->name << ", " << curr->age << ") ";
            curr = curr->nextName;
        }
        cout << endl;
    }

    void displayByAge() {
        Node* curr = headAge;
        while (curr) {
            cout << "(" << curr->name << ", " << curr->age << ") ";
            curr = curr->nextAge;
        }
        cout << endl;
    }
};

int main() {
    MultiList ml;
    ml.insert("Zaid", 25);
    ml.insert("Amit", 20);
    ml.insert("Rahul", 22);

    cout << "Sorted by Name: ";
    ml.displayByName();

    cout << "Sorted by Age: ";
    ml.displayByAge();

    return 0;
}
