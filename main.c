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
    getchar();
    return 0;
}
void runSimulation() {
    srand(1);
    int row = 25;
    int col = 25;
    int steps = 56;

    person** matrix = initializeMatrix(row, col);
    printMatrix(matrix, row, col);
    matrix[row/2-1][col/2-1].stage = 'X';

    for (int i = 0; i < steps; i++) {
        matrix = infected(matrix, row, col);
        printf("\n");
        printf("%d\n",i+1);
        printMatrix(matrix, row, col);
    }

}