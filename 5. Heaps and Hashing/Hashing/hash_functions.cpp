#include <iostream>
#include <cmath>
using namespace std;

// 1. Division method: h(k) = k % m
int divisionHash(int key, int tableSize) {
    return key % tableSize;
}

// 2. Mid-Square method: square key and extract middle digits
int midSquareHash(int key, int tableSize) {
    long long sq = 1LL * key * key;
    int middle = (sq / 10) % 100;
    return middle % tableSize;
}

// 3. Multiplication method: floor(m * (k * A mod 1))
int multiplicationHash(int key, int tableSize) {
    const double A = 0.6180339887; // (sqrt(5) - 1) / 2
    double val = key * A;
    double frac = val - floor(val);
    return (int)(tableSize * frac);
}

// 4. Folding method: split digits into parts and sum them
int foldingHash(int key, int tableSize) {
    int sum = 0;
    int temp = key;
    while (temp > 0) {
        sum += (temp % 100);
        temp /= 100;
    }
    return sum % tableSize;
}

int main() {
    int tableSize = 11;
    int keys[] = {1234, 5678, 9101, 2345, 6789};
    int n = sizeof(keys) / sizeof(keys[0]);

    cout << "Table size: " << tableSize << "\n\n";
    for (int i = 0; i < n; i++) {
        int k = keys[i];
        cout << "Key: " << k << endl;
        cout << "  Division:       index " << divisionHash(k, tableSize) << endl;
        cout << "  Mid-Square:     index " << midSquareHash(k, tableSize) << endl;
        cout << "  Multiplication: index " << multiplicationHash(k, tableSize) << endl;
        cout << "  Folding:        index " << foldingHash(k, tableSize) << endl;
    }

    return 0;
}
