#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "defines.h"
#include "contactCreation.h"

#include <stdint.h>

uint32_t rand32() {
    uint32_t r = 0;
    for (int i = 0; i < 3; i++) {
        // Shift left by 15 bits (since RAND_MAX is at least 2^15 - 1)
        r = (r << 15) | (rand() & 0x7FFF);
    }
    return r;
}


void validSwitch(int** adj, int x, int y, int amountPeople);
int index(int x, int y, int amountPeople);
/************************************************************
 * This function writes the array of contacts in a txt-file *
 ************************************************************/
void writeToFile(FILE* file, int amountPeople, int contactsPerPerson, int** contacts) {
    for (int row = 0; row < amountPeople; row++) {
        for (int col = 0; col < contactsPerPerson; col++) {
            fprintf(file, "%d ", contacts[row][col]);
        }
        fprintf(file, "\n");
    }
}


/*********************************************************************************************************
 * Makes an array of person (contacts + status), by reading txt-file and declare people as susceptible   *
 *********************************************************************************************************/
person* createPopulation(FILE* file, int amountPeople, int contactsPerPerson) {
    person* array = malloc(sizeof(person)*amountPeople);

    for (int personNumber = 0; personNumber < amountPeople; ++personNumber) {
        array[personNumber].status = susceptible;

        array[personNumber].contacts = malloc(sizeof(int)*contactsPerPerson);

        for (int contactNumber = 0; contactNumber < contactsPerPerson; ++contactNumber) {

            fscanf(file,"%d", &array[personNumber].contacts[contactNumber]);

        }

    }
    return array;

}

/***************************************
 * Generate contacts for every person  *
 ***************************************/
int** makeContacts(int amountPeople,int contactsPerPerson) {

    // Create a massive list consisting of every person (their ID) written out x (contactsPerPerson) amount of times.

    int* stubs = malloc(sizeof(int)*amountPeople*contactsPerPerson);
    int stubTotal = amountPeople*contactsPerPerson;

    for (int personID = 0; personID < amountPeople; ++personID) {
        for (int stubCount = 0; stubCount < contactsPerPerson; ++stubCount) {

            stubs[personID*contactsPerPerson+stubCount] = personID;

        }
    }
    printf("List made\n");
    //Shuffle the massive list using Fisher-Yates

    for (int i = stubTotal-1; i > 0 ; --i) {

        int j = rand32()% (i+1);

        int temp = stubs[i];
        stubs[i] = stubs[j];
        stubs[j] = temp;
    }
    printf("Shuffled\n");

    //Pairs up (1 with 2, 3 with 4 etc...) = creates list1 and list2 (meaning list1[0] is paired with list2[0])
    int* list1 = malloc(sizeof(int)*stubTotal/2);
    int* list2 = malloc(sizeof(int)*stubTotal/2);
    for (int i = 0; i < stubTotal; i += 2) {
        list1[i/2] = stubs[i];
        list2[i/2] = stubs[i+1];
    }
    free(stubs);
    printf("Paired up stubs\n");


    int* contactBook = malloc(sizeof(int)*stubTotal);
    int* currentContacts = calloc(amountPeople,sizeof(int));  //Keeps track of the current amount of contacts each person has


    // Checks for bad pairs (self loop (ex. 5 and 5), eller duplicates (ex. 2 and 5, and 5 and 2)

    int isBad;
    int badPairs = 0;

    for (int i = 0; i < (stubTotal/2); ++i) {
        isBad = 0;

        int id1 = list1[i];
        int id2 = list2[i];

        if (id1 == id2) { //check for self-loops
            isBad = 1;
        }


        if (!isBad) {
            for (int j = 0; j < currentContacts[id1]; ++j) {

                if (contactBook[id1*contactsPerPerson+j] == id2) {
                    isBad = 1;
                    break;
                }

            }
        }

        if (!isBad) {
            contactBook[id1 * contactsPerPerson + currentContacts[id1]++] = id2;
            contactBook[id2 * contactsPerPerson + currentContacts[id2]++] = id1;

        } else {
            list1[badPairs] = id1;
            list2[badPairs] = id2;
            badPairs++;
        }
    }

    printf("Found %d bad pairs",badPairs);









    //Creates an 2D array[personID] [contactNumber]

    // int** contactBook = malloc(sizeof(int*)*amountPeople);
    //
    // for (int i = 0; i < amountPeople; ++i) {
    //     contactBook[i] = malloc(sizeof(int)*contactsPerPerson);
    //
    //     for (int j = 0; j < contactsPerPerson; j++) {
    //         contactBook[i][j] = -1;
    //
    //     }
    // }

    // Reads through the list and adds the found contacts to each personID's list of contacts

    // for (int i = 0; i < (stubTotal/2); ++i) {
    //
    //     int id1 = list1[i];
    //     int id2 = list2[i];
    //
    //     //id1 is updated
    //     for (int contactPos = 0; contactPos < contactsPerPerson; ++contactPos) {
    //         if (contactBook[id1][contactPos] == -1) {
    //
    //             contactBook[id1][contactPos] = id2;
    //             break;
    //         }
    //
    //     }
    //     //id2 is updated
    //     for (int contactPos = 0; contactPos < contactsPerPerson; ++contactPos) {
    //         if (contactBook[id2][contactPos] == -1) {
    //
    //             contactBook[id2][contactPos] = id1;
    //             break;
    //         }
    //     }
    // }
    //
    // // We now have a 2D array with each persons (ID) contacts

    //return contactBook;
}

// void validSwitch(int** adj, int x, int y, int amountPeople) {
//     int randomX = rand() % amountPeople;
//     for (int i = 0; i < amountPeople; ++i) {
//         if (adj[randomX][i] > 0) {
//             if (adj[x][i] == 0 && adj[randomX][y] == 0) {
//                 adj[x][y] -= 1;
//                 adj[randomX][i] -= 1;
//                 adj[randomX][y] += 1;
//                 adj[x][i] += 1;
//                 break;
//             }
//         }
//     }
//     if (adj[x][y] > 1) validSwitch(adj, x, y, amountPeople);
// }
//
// int index(int x, int y, int amountPeople) {
//     return x + y * amountPeople;
// }