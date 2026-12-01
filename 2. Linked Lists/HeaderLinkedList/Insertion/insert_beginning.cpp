#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int val = 0) : data(val), next(nullptr) {}
};

void insertBeginning(Node* header, int val) {
    Node* newNode = new Node(val);
    newNode->next = header->next;
    header->next = newNode;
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
    insertBeginning(header, 30);
    insertBeginning(header, 20);
    insertBeginning(header, 10);
    display(header);
    return 0;
}
