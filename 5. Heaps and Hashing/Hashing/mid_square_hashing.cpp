#include <iostream>
using namespace std;

#define TABLE_SIZE 10

int mid_square_hash(int key) {
    int sq = key * key;
    return (sq / 10) % TABLE_SIZE;
}

int main() {
    int table[TABLE_SIZE];
    int keys[5] = {12, 25, 37, 42, 55};

    for (int i = 0; i < TABLE_SIZE; i++) {
        table[i] = -1;
    }

    cout << "Key\tSquare\tr\tIndex\n";
    for (int i = 0; i < 5; i++) {
        int sq = keys[i] * keys[i];
        int r = mid_square_hash(keys[i]);
        int index = r;

        // linear probing for collision resolution
        while (table[index] != -1) {
            index = (index + 1) % TABLE_SIZE;
        }
        table[index] = keys[i];

        cout << keys[i] << "\t" << sq << "\t" << r << "\t" << index << "\n";
    }

    return 0;
}
