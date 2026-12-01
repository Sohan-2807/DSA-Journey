#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int val = 0) : data(val), next(nullptr) {}
};

class CircularHeaderList {
    Node* header;

public:
    CircularHeaderList() {
        header = new Node(-1);
        header->next = header;
    }

    void insertBeginning(int val) {
        Node* newNode = new Node(val);
        newNode->next = header->next;
        header->next = newNode;
    }

    void insertEnd(int val) {
        Node* newNode = new Node(val);
        Node* temp = header;
        while (temp->next != header) {
            temp = temp->next;
        }
        temp->next = newNode;
        newNode->next = header;
    }

    void insertAtPosition(int val, int pos) {
        if (pos <= 1) {
            insertBeginning(val);
            return;
        }
        Node* temp = header;
        for (int i = 1; i < pos && temp->next != header; i++) {
            temp = temp->next;
        }
        Node* newNode = new Node(val);
        newNode->next = temp->next;
        temp->next = newNode;
    }

    void deleteBeginning() {
        if (header->next == header) return;
        Node* toDelete = header->next;
        header->next = toDelete->next;
        delete toDelete;
    }

    void deleteEnd() {
        if (header->next == header) return;
        Node* temp = header;
        while (temp->next->next != header) {
            temp = temp->next;
        }
        delete temp->next;
        temp->next = header;
    }

    void deleteAtPosition(int pos) {
        if (pos < 1 || header->next == header) return;
        Node* temp = header;
        for (int i = 1; i < pos && temp->next != header; i++) {
            temp = temp->next;
        }
        if (temp->next == header) return;
        Node* toDelete = temp->next;
        temp->next = toDelete->next;
        delete toDelete;
    }

    bool search(int key) {
        Node* temp = header->next;
        while (temp != header) {
            if (temp->data == key) return true;
            temp = temp->next;
        }
        return false;
    }

    int countNodes() {
        int count = 0;
        Node* temp = header->next;
        while (temp != header) {
            count++;
            temp = temp->next;
        }
        return count;
    }

    void display() {
        Node* temp = header->next;
        while (temp != header) {
            cout << temp->data << " -> ";
            temp = temp->next;
        }
        cout << "(Header)" << endl;
    }
};

int main() {
    CircularHeaderList list;
    list.insertEnd(10);
    list.insertEnd(20);
    list.insertEnd(30);
    list.insertBeginning(5);
    list.insertAtPosition(15, 3);

    cout << "Circular Header List (" << list.countNodes() << " nodes): ";
    list.display();

    cout << "Search 20: " << (list.search(20) ? "Found" : "Not Found") << endl;

    list.deleteBeginning();
    list.deleteEnd();
    list.deleteAtPosition(2);
    cout << "After deletions: ";
    list.display();

    return 0;
}
