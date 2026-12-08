#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int val = 0) : data(val), next(nullptr) {}
};

void insertEnd(Node* header, int val) {
    Node* temp = header;
    while (temp->next != nullptr) temp = temp->next;
    temp->next = new Node(val);
}

// Time Complexity: O(1)
// Space Complexity: O(1)
void deleteBeginning(Node* header) {
    if (header->next == nullptr) return;
    Node* toDelete = header->next;
    header->next = toDelete->next;
    delete toDelete;
}

void display(Node* header) {
    Node* temp = header->next;
    while (temp != nullptr) {
        cout << temp->data << " -> ";
        temp = temp->next;
    }
    cout << "NULL" << endl;
}

int main() {
    Node* header = new Node(-1);
    insertEnd(header, 10);
    insertEnd(header, 20);
    insertEnd(header, 30);
    deleteBeginning(header);
    display(header);
    return 0;
}
