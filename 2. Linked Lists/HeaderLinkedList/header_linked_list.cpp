#include <iostream>
using namespace std;

// Node definition
struct Node {
    int data;
    Node* next;
    Node(int val = 0) {
        data = val;
        next = nullptr;
    }
};

// 1. Grounded Header Linked List (Header node points to list, ends at nullptr)
class GroundedHeaderList {
    Node* header;

public:
    GroundedHeaderList() {
        header = new Node(-1); // Header node contains metadata (e.g. -1 or node count)
    }

    void insertBeginning(int val) {
        Node* newNode = new Node(val);
        newNode->next = header->next;
        header->next = newNode;
    }

    void insert(int val) {
        Node* newNode = new Node(val);
        Node* temp = header;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newNode;
    }

    void insertAtPosition(int val, int pos) {
        if (pos <= 1) {
            insertBeginning(val);
            return;
        }
        Node* temp = header;
        for (int i = 1; i < pos && temp->next != nullptr; i++) {
            temp = temp->next;
        }
        Node* newNode = new Node(val);
        newNode->next = temp->next;
        temp->next = newNode;
    }

    void deleteBeginning() {
        if (header->next == nullptr) return;
        Node* toDelete = header->next;
        header->next = toDelete->next;
        delete toDelete;
    }

    void deleteEnd() {
        if (header->next == nullptr) return;
        Node* temp = header;
        while (temp->next->next != nullptr) {
            temp = temp->next;
        }
        delete temp->next;
        temp->next = nullptr;
    }

    void deleteAtPosition(int pos) {
        if (pos < 1 || header->next == nullptr) return;
        Node* temp = header;
        for (int i = 1; i < pos && temp->next != nullptr; i++) {
            temp = temp->next;
        }
        if (temp->next == nullptr) return;
        Node* toDelete = temp->next;
        temp->next = toDelete->next;
        delete toDelete;
    }

    bool search(int key) {
        Node* temp = header->next;
        while (temp != nullptr) {
            if (temp->data == key) return true;
            temp = temp->next;
        }
        return false;
    }

    int countNodes() {
        int count = 0;
        Node* temp = header->next;
        while (temp != nullptr) {
            count++;
            temp = temp->next;
        }
        return count;
    }

    void display() {
        Node* temp = header->next; // Skip header
        while (temp != nullptr) {
            cout << temp->data << " -> ";
            temp = temp->next;
        }
        cout << "NULL" << endl;
    }
};

// 2. Circular Header Linked List (Header node points to list, last node points back to header)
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

    void insert(int val) {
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
    cout << "--- Grounded Header Linked List ---" << endl;
    GroundedHeaderList gList;
    gList.insert(10);
    gList.insert(20);
    gList.insert(30);
    gList.insertBeginning(5);
    gList.insertAtPosition(15, 3);
    cout << "List (" << gList.countNodes() << " nodes): ";
    gList.display();
    cout << "Search 20: " << (gList.search(20) ? "Found" : "Not Found") << endl;
    gList.deleteBeginning();
    gList.deleteEnd();
    gList.deleteAtPosition(2);
    cout << "After deletions: ";
    gList.display();

    cout << "\n--- Circular Header Linked List ---" << endl;
    CircularHeaderList cList;
    cList.insert(100);
    cList.insert(200);
    cList.insert(300);
    cList.insertBeginning(50);
    cList.insertAtPosition(150, 3);
    cout << "List (" << cList.countNodes() << " nodes): ";
    cList.display();
    cout << "Search 200: " << (cList.search(200) ? "Found" : "Not Found") << endl;
    cList.deleteBeginning();
    cList.deleteEnd();
    cList.deleteAtPosition(2);
    cout << "After deletions: ";
    cList.display();

    return 0;
}

