#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int val) {
        data = val;
        next = nullptr;
    }
};

void insertBeginning(Node*& head, int val) {
    Node* newNode = new Node(val);
    if (head == nullptr) {
        head = newNode;
        newNode->next = head;
        return;
    }

    Node* temp = head;
    while (temp->next != head) {
        temp = temp->next;
    }
    newNode->next = head;
    temp->next = newNode;
    head = newNode;
}

void insertEnd(Node*& head, int val) {
    Node* newNode = new Node(val);
    if (head == nullptr) {
        head = newNode;
        newNode->next = head;
        return;
    }

    Node* temp = head;
    while (temp->next != head) {
        temp = temp->next;
    }
    temp->next = newNode;
    newNode->next = head;
}

void insertAtPosition(Node*& head, int val, int pos) {
    if (pos <= 1 || head == nullptr) {
        insertBeginning(head, val);
        return;
    }

    Node* temp = head;
    for (int i = 1; i < pos - 1 && temp->next != head; i++) {
        temp = temp->next;
    }

    Node* newNode = new Node(val);
    newNode->next = temp->next;
    temp->next = newNode;
}

void deleteBeginning(Node*& head) {
    if (head == nullptr) return;
    if (head->next == head) {
        delete head;
        head = nullptr;
        return;
    }

    Node* temp = head;
    while (temp->next != head) {
        temp = temp->next;
    }

    Node* toDelete = head;
    temp->next = head->next;
    head = head->next;
    delete toDelete;
}

void deleteEnd(Node*& head) {
    if (head == nullptr) return;
    if (head->next == head) {
        delete head;
        head = nullptr;
        return;
    }

    Node* temp = head;
    while (temp->next->next != head) {
        temp = temp->next;
    }

    Node* toDelete = temp->next;
    temp->next = head;
    delete toDelete;
}

void deleteAtPosition(Node*& head, int pos) {
    if (head == nullptr || pos < 1) return;
    if (pos == 1) {
        deleteBeginning(head);
        return;
    }

    Node* temp = head;
    for (int i = 1; i < pos - 1 && temp->next != head; i++) {
        temp = temp->next;
    }

    if (temp->next == head) return;

    Node* toDelete = temp->next;
    temp->next = toDelete->next;
    delete toDelete;
}

bool search(Node* head, int key) {
    if (head == nullptr) return false;
    Node* temp = head;
    do {
        if (temp->data == key) return true;
        temp = temp->next;
    } while (temp != head);
    return false;
}

int countNodes(Node* head) {
    if (head == nullptr) return 0;
    int count = 0;
    Node* temp = head;
    do {
        count++;
        temp = temp->next;
    } while (temp != head);
    return count;
}

void display(Node* head) {
    if (head == nullptr) {
        cout << "List is empty" << endl;
        return;
    }

    Node* temp = head;
    do {
        cout << temp->data << " -> ";
        temp = temp->next;
    } while (temp != head);
    cout << "(Head)" << endl;
}

int main() {
    Node* head = nullptr;

    insertEnd(head, 10);
    insertEnd(head, 20);
    insertEnd(head, 30);
    insertBeginning(head, 5);
    insertAtPosition(head, 15, 3);

    cout << "Circular Linked List (" << countNodes(head) << " nodes): ";
    display(head);

    cout << "Search 20: " << (search(head, 20) ? "Found" : "Not Found") << endl;

    deleteBeginning(head);
    cout << "After deleteBeginning: ";
    display(head);

    deleteEnd(head);
    cout << "After deleteEnd: ";
    display(head);

    deleteAtPosition(head, 2);
    cout << "After deleteAtPosition(2): ";
    display(head);

    return 0;
}

