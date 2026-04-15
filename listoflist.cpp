#include <iostream>
#include <list>
#include <vector>

using namespace std;

int main() {
    // List of List define karna
    list<list<int>> listOfLists;

    // Pehli list banana
    list<int> l1 = {1, 2, 3};
    // Dusri list banana
    list<int> l2 = {4, 5};
    // Teesri list banana
    list<int> l3 = {6, 7, 8, 9};

    // Main list mein in lists ko add karna
    listOfLists.push_back(l1);
    listOfLists.push_back(l2);
    listOfLists.push_back(l3);

    // List of List ko traverse (print) karna
    cout << "List of Lists contents:" << endl;
    for (const auto& innerList : listOfLists) {
        for (int val : innerList) {
            cout << val << " ";
        }
        cout << "| "; // Har inner list ke baad separator
    }

    return 0;
}
