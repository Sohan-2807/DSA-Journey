#include <iostream>
using namespace std;

enum SlotState { EMPTY, OCCUPIED, DELETED };

class LinearProbing {
    int* table;
    SlotState* state;
    int capacity;
    int size;

    int hash(int key) {
        return (key % capacity + capacity) % capacity;
    }

public:
    LinearProbing(int cap = 7) {
        capacity = cap;
        size = 0;
        table = new int[capacity];
        state = new SlotState[capacity];
        for (int i = 0; i < capacity; i++) {
            state[i] = EMPTY;
        }
    }

    ~LinearProbing() {
        delete[] table;
        delete[] state;
    }

    // Insert key using linear probing
    bool insert(int key) {
        if (size == capacity) {
            cout << "Table full\n";
            return false;
        }

        int idx = hash(key);
        int deletedIdx = -1;

        for (int i = 0; i < capacity; i++) {
            int probe = (idx + i) % capacity;

            if (state[probe] == OCCUPIED && table[probe] == key) {
                return false; // key already exists
            }
            if (state[probe] == DELETED && deletedIdx == -1) {
                deletedIdx = probe;
            }
            if (state[probe] == EMPTY) {
                int target = (deletedIdx != -1) ? deletedIdx : probe;
                table[target] = key;
                state[target] = OCCUPIED;
                size++;
                return true;
            }
        }

        if (deletedIdx != -1) {
            table[deletedIdx] = key;
            state[deletedIdx] = OCCUPIED;
            size++;
            return true;
        }
        return false;
    }

    // Search key, returns index or -1
    int search(int key) {
        int idx = hash(key);
        for (int i = 0; i < capacity; i++) {
            int probe = (idx + i) % capacity;
            if (state[probe] == EMPTY) return -1;
            if (state[probe] == OCCUPIED && table[probe] == key) return probe;
        }
        return -1;
    }

    // Delete key (mark slot as DELETED)
    bool remove(int key) {
        int idx = search(key);
        if (idx == -1) return false;
        state[idx] = DELETED;
        size--;
        return true;
    }

    void display() {
        for (int i = 0; i < capacity; i++) {
            cout << i << ": ";
            if (state[i] == OCCUPIED)
                cout << table[i];
            else if (state[i] == DELETED)
                cout << "[DELETED]";
            else
                cout << "[EMPTY]";
            cout << endl;
        }
    }
};

int main() {
    LinearProbing ht(7);

    // Colliding keys: 10 % 7 = 3, 17 % 7 = 3, 24 % 7 = 3
    ht.insert(10);
    ht.insert(17);
    ht.insert(24);
    ht.insert(15);
    ht.insert(8);

    cout << "Linear Probing Table:" << endl;
    ht.display();

    cout << "\nSearch 17: index " << ht.search(17) << endl;
    cout << "Search 99: index " << ht.search(99) << endl;

    cout << "\nDeleting 17..." << endl;
    ht.remove(17);
    ht.display();

    // Verify 24 is still found after 17 was deleted
    cout << "\nSearch 24: index " << ht.search(24) << endl;

    return 0;
}
