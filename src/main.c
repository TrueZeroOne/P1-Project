#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "defines.h"
#include "matrixOps.h"
#include "contactCreation.h"





void runSimulationGrid();

void generateTxtFile(int people,int contacts);

person* structArrayFromTxt(int people,int contacts);





int main(void) {

    //srand(1);
    srand(time(NULL));
    printf("%d",rand());

    int people = 1000000, contacts = 14;

    //structArrayFromTxt(people,contacts);

    generateTxtFile(people,contacts);

    //runSimulationGrid();
    return 0;
}
void runSimulationGrid() {
    int row = 25;
    int col = 25;
    int steps = 56;

    person** matrix = initializeMatrix(row, col);
    printMatrix(matrix, row, col);
    matrix[row/2-1][col/2-1].status = infected;

    for (int i = 0; i < steps; i++) {
        infectedGrid(matrix, row, col);
        printf("\n");
        printf("%d\n",i+1);
        printMatrix(matrix, row, col);
    }

}

void generateTxtFile(int people,int contacts) {

    int** array = makeContacts(people, contacts);

    FILE *file = fopen("contactsTest.txt", "w");
    writeToFile(file, people, contacts, array);
    fclose(file);

}

person* structArrayFromTxt(int people,int contacts) {

    FILE *readingFile = fopen("contactsTest.txt", "r");

    person* population= createPopulation(readingFile,people,contacts);

    fclose(readingFile);

    return population;
}