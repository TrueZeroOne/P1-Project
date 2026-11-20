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
            person.status = susceptible;
            matrix[i][j] = person;
        }
    }
    return matrix;
}
person** infectedGrid(person** matrix, int row, int col) {
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
            if (matrix[i][j].status == infected) {
                for (int k = 0; k < 3; k++) {
                    for (int l = 0; l < 3; l++) {
                        if (i+k-1 >= 0 && i+k-1 < col && j+l-1 >= 0 && j+l-1 < row && matrix[i+k-1][j+l-1].status == susceptible) {
                            if (rand() % 10 == 0) {
                                matrix[i+k-1][j+l-1].status = 2;
                            }
                        }
                    }
                }
            }
        }
    }
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
            if (matrix[i][j].status == 2) {
                matrix[i][j].status = infected;
            }
        }
    }
    return matrix;
}
void printMatrix( person** matrix, int row, int col) {
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
            switch (matrix[i][j].status) {
                case susceptible: {
                    printf("\033[1;32m%c\033[0m  ", matrix[i][j].status);
                    break;
                }
                case infected: {
                    printf("\033[1;31m%c\033[0m  ", matrix[i][j].status);
                    break;
                }
                default: {
                    printf("%c  ", matrix[i][j].status);
                    break;
                }
            }
        }
        printf("\n");
    }
}
