#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "defines.h"
#include "matrixOps.h"



void runSimulation();

person** infected(person** matrix, int row, int col);

int main(void) {

    runSimulation();

    return 0;
}
void runSimulation() {
    srand(time(NULL));
    int row = 10;
    int col = 10;

    person** matrix = initializeMatrix(row, col);
    printMatrix(matrix, row, col);
    matrix[5][5].stage = 'X';
    matrix = infected(matrix, row, col);
    printf("\n");
    printMatrix(matrix, row, col);
}

// Unfinished
person** infected(person** matrix, int row, int col) {
    person tempMatrix[row][col];
    memcpy(tempMatrix, matrix, row * col * sizeof(person));
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
            if (matrix[i][j].stage == 'X') {
                for (int k = -1; k < 2; k++) {
                    for (int l = -1; l < 2; l++) {
                        if (i+k >= 0 && i+k < 10 && j+l >= 0 && j+l < 10 && matrix[i+k][j+l].stage == 'O') {
                            /*if (rand() % 10 == 0) {
                                tempMatrix[i+k][j+l].stage = 'X';
                            }*/

                        }
                    }
                }
            }
        }
    }
    memcpy(matrix, tempMatrix, row * col * sizeof(person));
    return matrix;
}