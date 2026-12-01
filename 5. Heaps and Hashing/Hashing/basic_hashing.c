#include <stdio.h>

#define TABLE_SIZE 5

int division_hash(int key) {
    return key % TABLE_SIZE;
}

int main(void) {
    int table[TABLE_SIZE];
    int keys[TABLE_SIZE] = {12, 25, 37, 42, 55};

    for (int i = 0; i < TABLE_SIZE; i++) {
        table[i] = -1;
    }

    for (int i = 0; i < TABLE_SIZE; i++) {
        int index = division_hash(keys[i]);
        while (table[index] != -1) {
            index = (index + 1) % TABLE_SIZE;
        }
        table[index] = keys[i];
    }

    for (int i = 0; i < TABLE_SIZE; i++) {
        printf("Index %d -> %d\n", i, table[i]);
    }

    return 0;
}
