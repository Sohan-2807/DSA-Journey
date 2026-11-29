#include <iostream>
using namespace std;

// Node for separate chaining linked list
struct Node {
    int key;
    int value;
    Node* next;

    Node(int k, int v) : key(k), value(v), next(nullptr) {}
};

class ChainedHashTable {
    int capacity;
    Node** table;

    int hashFunction(int key) {
        return key % capacity;
    }

public:
    ChainedHashTable(int cap = 7) {
        capacity = cap;
        table = new Node*[capacity];
        for (int i = 0; i < capacity; i++) {
            table[i] = nullptr;
        }
    }

    ~ChainedHashTable() {
        for (int i = 0; i < capacity; i++) {
            Node* curr = table[i];
            while (curr != nullptr) {
                Node* temp = curr;
                curr = curr->next;
                delete temp;
            }
        }
        delete[] table;
    }

    // Insert key-value pair
    void insert(int key, int value) {
        int idx = hashFunction(key);
        Node* curr = table[idx];

        // Check if key already exists, update value
        while (curr != nullptr) {
            if (curr->key == key) {
                curr->value = value;
                return;
            }
            curr = curr->next;
        }

        // Insert at head of linked list
        Node* newNode = new Node(key, value);
        newNode->next = table[idx];
        table[idx] = newNode;
    }

    // Search for key, returns value or -1 if not found
    int search(int key) {
        int idx = hashFunction(key);
        Node* curr = table[idx];
        while (curr != nullptr) {
            if (curr->key == key) return curr->value;
            curr = curr->next;
        }
        return -1;
    }

    // Remove key from hash table
    void remove(int key) {
        int idx = hashFunction(key);
        Node* curr = table[idx];
        Node* prev = nullptr;

        while (curr != nullptr && curr->key != key) {
            prev = curr;
            curr = curr->next;
        }

        if (curr == nullptr) return; // not found

        if (prev == nullptr) {
            table[idx] = curr->next;
        } else {
            prev->next = curr->next;
        }
        delete curr;
    }

    void display() {
        for (int i = 0; i < capacity; i++) {
            cout << "Bucket " << i << ": ";
            Node* curr = table[i];
            while (curr != nullptr) {
                cout << "[" << curr->key << ":" << curr->value << "] -> ";
                curr = curr->next;
            }
            cout << "NULL" << endl;
        }
    }
};

int main() {
    ChainedHashTable ht(7);

    // Colliding keys: 10 % 7 = 3, 24 % 7 = 3, 31 % 7 = 3
    ht.insert(10, 100);
    ht.insert(20, 200);
    ht.insert(24, 300);
    ht.insert(31, 400);
    ht.insert(15, 500);

    cout << "Hash Table (Separate Chaining):" << endl;
    ht.display();

    cout << "\nSearch key 24: " << ht.search(24) << endl;
    cout << "Search key 99: " << ht.search(99) << endl;

    cout << "\nDeleting key 24..." << endl;
    ht.remove(24);
    ht.display();

    return 0;
}
