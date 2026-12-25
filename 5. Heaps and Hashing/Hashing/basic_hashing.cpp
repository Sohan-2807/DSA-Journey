#include <iostream>
using namespace std;

#define TABLE_SIZE 5

int division_hash(int key) {
    return key % TABLE_SIZE;
}

int main() {
    int table[TABLE_SIZE];
    int keys[TABLE_SIZE] = {12, 25, 37, 42, 55};

    for (int i = 0; i < TABLE_SIZE; i++) {
        table[i] = -1;
    }

    // Insert keys using linear probing for collision resolution
    for (int i = 0; i < TABLE_SIZE; i++) {
        int index = division_hash(keys[i]);
        while (table[index] != -1) {
            index = (index + 1) % TABLE_SIZE;
        }
        table[index] = keys[i];
    }

    for (int i = 0; i < TABLE_SIZE; i++) {
        cout << "Index " << i << " -> " << table[i] << '\n';
    }

    return 0;
}
