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

int countNodes(Node* header) {
    int count = 0;
    Node* temp = header->next;
    while (temp != nullptr) {
        count++;
        temp = temp->next;
    }
    return count;
}

int main() {
    Node* header = new Node(-1);
    insertEnd(header, 10);
    insertEnd(header, 20);
    insertEnd(header, 30);
    cout << "Total nodes: " << countNodes(header) << endl;
    return 0;
}
