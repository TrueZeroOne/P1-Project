#include <stdio.h>
#include <stdlib.h>
#include "matrixOps.h"
#include "defines.h"


void runSimulation();

person** infect(person** matrix, int row, int col);

int main(void) {

    runSimulation();

    return 0;
}
void runSimulation() {
    int row = 10;
    int col = 10;

    person** matrix = initializeMatrix(row, col);
    printMatrix(matrix, row, col);
}

// Unfinished
person** infect(person** matrix, int row, int col) {
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
            if (matrix[i][j].stage == 'X') {

            }
        }
    }
}