#include <stdlib.h>
#include <stdio.h>
#include "defines.h"
#include "matrixOps.h"

person** initializeMatrix(int row, int col) {
    person** matrix;
    matrix = ( person**)malloc(row * sizeof( person*));
    for (int i = 0; i < row; i++)
        matrix[i] = (person*)malloc(col * sizeof( person));
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
             person person;
            person.stage = 'O';
            matrix[i][j] = person;
        }
    }
    return matrix;
}
void printMatrix( person** matrix, int row, int col) {
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
            printf("%c  ", matrix[i][j].stage);
        }
        printf("\n");
    }
}
