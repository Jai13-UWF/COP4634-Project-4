
#include <iostream>

using namespace std;

// Global matrix with 20480 rows and 4096 bytes per row
char matrix[20480][4096];

// Writes to the matrix in row-major order
void writeRow() {
    for (int i = 0; i < 20480; i++) {
        for (int j = 0; j < 4096; j++) {
            matrix[i][j] = 'A';
        }
    }
}

// Reads the matrix in row-major order
void readRow() {
    volatile char value;

    for (int i = 0; i < 20480; i++) {
        for (int j = 0; j < 4096; j++) {
            value = matrix[i][j];
        }
    }
}

// Writes to the matrix in column-major order
void writeCol() {
    for (int j = 0; j < 4096; j++) {
        for (int i = 0; i < 20480; i++) {
            matrix[i][j] = 'B';
        }
    }
}

// Reads the matrix in column-major order
void readCol() {
    volatile char value;

    for (int j = 0; j < 4096; j++) {
        for (int i = 0; i < 20480; i++) {
            value = matrix[i][j];
        }
    }
}

int main() {
    cout << "Memory Management Project" << endl;

    // Test all four memory-access operations
    writeRow();
    writeCol();
    readRow();
    readCol();

    cout << "All memory operations complete." << endl;

    return 0;
}
