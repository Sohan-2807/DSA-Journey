#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* prev;
    Node* next;

    Node(int val) {
        data = val;
        prev = nullptr;
        next = nullptr;
    }
};

// Insert at beginning
void insertBeginning(Node*& head, int val) {
    Node* newNode = new Node(val);
    if (head != nullptr) {
        head->prev = newNode;
        newNode->next = head;
    }
    head = newNode;
}

// Insert at end
void insertEnd(Node*& head, int val) {
    Node* newNode = new Node(val);
    if (head == nullptr) {
        head = newNode;
        return;
    }
    Node* temp = head;
    while (temp->next != nullptr) {
        temp = temp->next;
    }
    temp->next = newNode;
    newNode->prev = temp;
}

// Insert at specific position (1-based)
void insertAtPosition(Node*& head, int val, int pos) {
    if (pos <= 1 || head == nullptr) {
        insertBeginning(head, val);
        return;
    }
    Node* temp = head;
    for (int i = 1; i < pos - 1 && temp->next != nullptr; i++) {
        temp = temp->next;
    }
    if (temp->next == nullptr) {
        insertEnd(head, val);
        return;
    }
    Node* newNode = new Node(val);
    newNode->next = temp->next;
    newNode->prev = temp;
    temp->next->prev = newNode;
    temp->next = newNode;
}

// Delete at beginning
void deleteBeginning(Node*& head) {
    if (head == nullptr) return;
    Node* temp = head;
    head = head->next;
    if (head != nullptr) {
        head->prev = nullptr;
    }
    delete temp;
}

// Delete at end
void deleteEnd(Node*& head) {
    if (head == nullptr) return;
    if (head->next == nullptr) {
        delete head;
        head = nullptr;
        return;
    }
    Node* temp = head;
    while (temp->next != nullptr) {
        temp = temp->next;
    }
    temp->prev->next = nullptr;
    delete temp;
}

// Delete at specific position (1-based)
void deleteAtPosition(Node*& head, int pos) {
    if (head == nullptr || pos < 1) return;
    if (pos == 1) {
        deleteBeginning(head);
        return;
    }
    Node* temp = head;
    for (int i = 1; i < pos && temp != nullptr; i++) {
        temp = temp->next;
    }
    if (temp == nullptr) return;
    if (temp->next != nullptr) {
        temp->next->prev = temp->prev;
    }
    if (temp->prev != nullptr) {
        temp->prev->next = temp->next;
    }
    delete temp;
}

// Count total nodes
int countNodes(Node* head) {
    int count = 0;
    Node* temp = head;
    while (temp != nullptr) {
        count++;
        temp = temp->next;
    }
    return count;
}

// Search for an element
bool search(Node* head, int key) {
    Node* temp = head;
    while (temp != nullptr) {
        if (temp->data == key) return true;
        temp = temp->next;
    }
    return false;
}

// Reverse the doubly linked list
void reverse(Node*& head) {
    Node* curr = head;
    Node* temp = nullptr;
    while (curr != nullptr) {
        temp = curr->prev;
        curr->prev = curr->next;
        curr->next = temp;
        curr = curr->prev;
    }
    if (temp != nullptr) {
        head = temp->prev;
    }
}

// Traversal forward and backward
void displayForward(Node* head) {
    Node* temp = head;
    while (temp != nullptr) {
        cout << temp->data << " <-> ";
        temp = temp->next;
    }
    cout << "NULL" << endl;
}

void displayBackward(Node* head) {
    if (head == nullptr) {
        cout << "NULL" << endl;
        return;
    }
    Node* temp = head;
    while (temp->next != nullptr) {
        temp = temp->next;
    }
    while (temp != nullptr) {
        cout << temp->data << " <-> ";
        temp = temp->prev;
    }
    cout << "NULL" << endl;
}

int main() {
    Node* head = nullptr;

    insertEnd(head, 10);
    insertEnd(head, 20);
    insertEnd(head, 30);
    insertBeginning(head, 5);
    insertAtPosition(head, 15, 3);

    cout << "Doubly Linked List (Forward, " << countNodes(head) << " nodes): ";
    displayForward(head);

    cout << "Doubly Linked List (Backward): ";
    displayBackward(head);

    cout << "Searching for 20: " << (search(head, 20) ? "Found" : "Not Found") << endl;

    reverse(head);
    cout << "After reverse: ";
    displayForward(head);

    deleteBeginning(head);
    cout << "After deleteBeginning: ";
    displayForward(head);

    deleteEnd(head);
    cout << "After deleteEnd: ";
    displayForward(head);

    deleteAtPosition(head, 2);
    cout << "After deleteAtPosition(2): ";
    displayForward(head);

    return 0;
}

