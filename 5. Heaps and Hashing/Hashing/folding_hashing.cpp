#include <iostream>
using namespace std;

#define TABLE_SIZE 10

int folding_hash(int key) {
    int sum = 0;
    while (key > 0) {
        sum += key % 100;
        key /= 100;
    }
    return sum % TABLE_SIZE;
}

int main() {
    int table[TABLE_SIZE];
    int keys[5] = {1234, 5678, 9101, 2345, 6789};

    for (int i = 0; i < TABLE_SIZE; i++) {
        table[i] = -1;
    }

    cout << "Key\tr\tIndex\n";
    for (int i = 0; i < 5; i++) {
        int r = folding_hash(keys[i]);
        int index = r;

        while (table[index] != -1) {
            index = (index + 1) % TABLE_SIZE;
        }
        table[index] = keys[i];

        cout << keys[i] << "\t" << r << "\t" << index << "\n";
    }

    return 0;
}
