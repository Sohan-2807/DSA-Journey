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

bool search(Node* header, int key) {
    Node* temp = header->next;
    while (temp != nullptr) {
        if (temp->data == key) return true;
        temp = temp->next;
    }
    return false;
}

int main() {
    Node* header = new Node(-1);
    insertEnd(header, 10);
    insertEnd(header, 20);
    insertEnd(header, 30);
    cout << "Search 20: " << (search(header, 20) ? "Found" : "Not Found") << endl;
    return 0;
}
