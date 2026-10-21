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
    srand(3);
    int row = 10;
    int col = 10;

    person** matrix = initializeMatrix(row, col);
    printMatrix(matrix, row, col);
    matrix[4][4].stage = 'X';

    for (int i = 0; i < 25; i++) {
        matrix = infected(matrix, row, col);
        printf("\n");
        printf("%d\n",i+1);
        printMatrix(matrix, row, col);
    }

}

// Unfinished
person** infected(person** matrix, int row, int col) {
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
            if (matrix[i][j].stage == 'X') {
                for (int k = 0; k < 3; k++) {
                    for (int l = 0; l < 3; l++) {
                        if (i+k-1 >= 0 && i+k-1 < 10 && j+l-1 >= 0 && j+l-1 < 10 && matrix[i+k-1][j+l-1].stage == 'O') {
                            if (rand() % 10 == 0) {
                                matrix[i+k-1][j+l-1].stage = 'T';
                            }
                            //matrix[i+k-1][j+l-1].stage = 'T';
                        }
                    }
                }
            }
        }
    }
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
            if (matrix[i][j].stage == 'T') {
                matrix[i][j].stage = 'X';
            }
        }
    }
    return matrix;
}