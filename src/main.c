#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "defines.h"
#include "matrixOps.h"
#include "contactCreation.h"





void runSimulationGrid();



int main(void) {

    //srand(1);
    srand(time(NULL));
    /*int grid[10][3] = {{1, 4, 5},
                        {0, 2, 6},
                        {1, 3, 7,},
                        {2, 4, 8},
                        {3, 0, 9},
                        {0 ,7 ,8},
                        {1,8, 9,},
                        {2, 5, 9},
                        {3, 5, 6},
                        {4, 6, 7}};
    int** array =malloc(sizeof(int*)*10);
    for (int i = 0; i < 10; i++) {
        array[i] = malloc(sizeof(int) * 3);
        array[i] = grid[i];
    }*/

    int people = 100000, contacts = ;

    int** array = makeContacts(people, contacts);

    FILE *file = fopen("contactsTest.txt", "w");
    writeToFile(file, people, contacts, array);
    fclose(file);

    // FILE *readingFile = fopen("contactsTest.txt", "r");
    //
    // createPopulation(readingFile,people,contacts);
    //
    // fclose(readingFile);

    //runSimulationGrid();
    return 0;
}
void runSimulationGrid() {
    int row = 25;
    int col = 25;
    int steps = 56;

    person** matrix = initializeMatrix(row, col);
    printMatrix(matrix, row, col);
    matrix[row/2-1][col/2-1].status = 1;

    for (int i = 0; i < steps; i++) {
        infectedGrid(matrix, row, col);
        printf("\n");
        printf("%d\n",i+1);
        printMatrix(matrix, row, col);
    }

}