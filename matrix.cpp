#include <iostream>
#include <iomanip>
#include <ctime>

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

// Measures the average runtime of an operation over 10 repetitions
double measureTime(void (*operation)()) {
    timespec start, end;

    clock_gettime(CLOCK_MONOTONIC, &start);

    for (int i = 0; i < 10; i++) {
        operation();
    }

    clock_gettime(CLOCK_MONOTONIC, &end);

    double elapsed = (end.tv_sec - start.tv_sec)
                   + (end.tv_nsec - start.tv_nsec) / 1e9;

    return elapsed / 10;
}

int main() {
    cout << "Memory Management Project" << endl;

    // Measure the average runtime of all four operations
    double writeRowTime = measureTime(writeRow);
    double writeColTime = measureTime(writeCol);
    double readRowTime = measureTime(readRow);
    double readColTime = measureTime(readCol);

    // Display results in seconds
    cout << fixed << setprecision(6);

    cout << "Write Row: " << writeRowTime << " seconds" << endl;
    cout << "Write Col: " << writeColTime << " seconds" << endl;
    cout << "Read Row:  " << readRowTime << " seconds" << endl;
    cout << "Read Col:  " << readColTime << " seconds" << endl;

    return 0;
}