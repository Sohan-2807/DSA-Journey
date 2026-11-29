#include <iostream>
using namespace std;

enum SlotState { EMPTY, OCCUPIED, DELETED };

class DoubleHashing {
    int* table;
    SlotState* state;
    int capacity;
    int R; // Prime smaller than capacity
    int size;

    int hash1(int key) {
        return (key % capacity + capacity) % capacity;
    }

    // Secondary hash: R - (key % R) ensures non-zero step
    int hash2(int key) {
        return R - (key % R);
    }

public:
    DoubleHashing(int cap = 11, int primeR = 7) {
        capacity = cap;
        R = primeR;
        size = 0;
        table = new int[capacity];
        state = new SlotState[capacity];
        for (int i = 0; i < capacity; i++) {
            state[i] = EMPTY;
        }
    }

    ~DoubleHashing() {
        delete[] table;
        delete[] state;
    }

    // Insert key using double hashing: (h1 + i * h2) % capacity
    bool insert(int key) {
        if (size >= capacity) {
            cout << "Table full\n";
            return false;
        }

        int h1 = hash1(key);
        int h2 = hash2(key);
        int deletedIdx = -1;

        for (int i = 0; i < capacity; i++) {
            int probe = (h1 + i * h2) % capacity;

            if (state[probe] == OCCUPIED && table[probe] == key) {
                return false;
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

    int search(int key) {
        int h1 = hash1(key);
        int h2 = hash2(key);

        for (int i = 0; i < capacity; i++) {
            int probe = (h1 + i * h2) % capacity;
            if (state[probe] == EMPTY) return -1;
            if (state[probe] == OCCUPIED && table[probe] == key) return probe;
        }
        return -1;
    }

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
    DoubleHashing ht(11, 7);

    // Colliding keys take different step sizes
    ht.insert(22); // 22 % 11 = 0, h2 = 7 - (22 % 7) = 6
    ht.insert(33); // 33 % 11 = 0, h2 = 7 - (33 % 7) = 2 -> probe 2
    ht.insert(44); // 44 % 11 = 0, h2 = 7 - (44 % 7) = 5 -> probe 5
    ht.insert(15);
    ht.insert(26);

    cout << "Double Hashing Table:" << endl;
    ht.display();

    cout << "\nSearch 33: index " << ht.search(33) << endl;
    cout << "Search 99: index " << ht.search(99) << endl;

    cout << "\nDeleting 33..." << endl;
    ht.remove(33);
    ht.display();

    cout << "\nSearch 44 after deleting 33: index " << ht.search(44) << endl;

    return 0;
}
