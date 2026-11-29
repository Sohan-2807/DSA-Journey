#include <iostream>
using namespace std;

enum SlotState { EMPTY, OCCUPIED, DELETED };

class QuadraticProbing {
    int* table;
    SlotState* state;
    int capacity;
    int size;

    int hash(int key) {
        return (key % capacity + capacity) % capacity;
    }

public:
    QuadraticProbing(int cap = 11) {
        capacity = cap;
        size = 0;
        table = new int[capacity];
        state = new SlotState[capacity];
        for (int i = 0; i < capacity; i++) {
            state[i] = EMPTY;
        }
    }

    ~QuadraticProbing() {
        delete[] table;
        delete[] state;
    }

    // Insert key using quadratic probing: (hash + i^2) % capacity
    bool insert(int key) {
        if (size >= capacity) {
            cout << "Table full\n";
            return false;
        }

        int idx = hash(key);
        int deletedIdx = -1;

        for (int i = 0; i < capacity; i++) {
            int probe = (idx + i * i) % capacity;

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
        int idx = hash(key);
        for (int i = 0; i < capacity; i++) {
            int probe = (idx + i * i) % capacity;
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
    QuadraticProbing ht(11);

    ht.insert(22);
    ht.insert(33); // 33 % 11 = 0, jumps to (0 + 1^2) % 11 = 1
    ht.insert(44); // 44 % 11 = 0, jumps to (0 + 2^2) % 11 = 4
    ht.insert(55); // 55 % 11 = 0, jumps to (0 + 3^2) % 11 = 9
    ht.insert(15);

    cout << "Quadratic Probing Table:" << endl;
    ht.display();

    cout << "\nSearch 44: index " << ht.search(44) << endl;
    cout << "Search 99: index " << ht.search(99) << endl;

    cout << "\nDeleting 33..." << endl;
    ht.remove(33);
    ht.display();

    cout << "\nSearch 44 after deleting 33: index " << ht.search(44) << endl;

    return 0;
}
