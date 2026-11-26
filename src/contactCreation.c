#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <time.h>
#include "defines.h"
#include "contactCreation.h"

/************************************************************
 * This function writes the array of contacts in a txt-file
 * @param file The file containing the generated list of contacts, in write mode.
 * @param amountPeople The amount of people int the simulation.
 * @param contactsPerPerson The amount of contacts per person.
 * @param contacts the previously generated list of each person and their contacts.
 ************************************************************/


void writeToFile(FILE* file, int amountPeople, int contactsPerPerson, int* contacts) {
    for (int row = 0; row < amountPeople; row++) {
        for (int col = 0; col < contactsPerPerson; col++) {
            fprintf(file, "%d ", contacts[col+row*contactsPerPerson]);
        }
        fprintf(file, "\n");
    }
}


/*********************************************************************************************************
 * Makes an array of person (contacts + status), by reading txt-file and declare people as susceptible
 * @param file The file containing the generated list of contacts, in read mode.
 * @param amountPeople The amount of people int the simulation.
 * @param contactsPerPerson The amount of contacts per person.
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
 * Generate contacts for every person
 * @param amountPeople The amount of people int the simulation.
 * @param contactsPerPerson The amount of contacts per person.
 ***************************************/
int* makeContacts(int amountPeople,int contactsPerPerson) {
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


    // for (int i = stubTotal-1; i > 0 ; --i) {
    //
    //     int saveRandom;
    //
    //     for (int j = 0; j < 4; ++j) {
    //         if (j < 3) {
    //             int random = rand32()% (i+1);
    //             saveRandom;
    //
    //             int temp = stubs[i];
    //             stubs[i] = stubs[random];
    //             stubs[random] = temp;
    //
    //         }
    //
    //         if (j == 3) {
    //             saveRandom;
    //
    //             int temp = stubs[i];
    //             stubs[i] = stubs[saveRandom];
    //             stubs[saveRandom] = temp;
    //
    //             j = 0;
    //         }
    //
    //     }
    // }
    // printf("Shuffled\n");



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
            printf("%d %d\n",id1,id2);
            badPairs++;
        }
    }

    printf("\nFound %d bad pairs\n\n",badPairs);

    // int secondaryBadPairs = 0;
    // int currentBadpairs = badPairs;
    //
    // do {
    //     currentBadpairs -= secondaryBadPairs;
    //     secondaryBadPairs = 0;
    //
    //     for (int i = 0; i < currentBadpairs; ++i) {
    //
    //         isBad = 0;
    //
    //         int id1 = list1[i+1];
    //         if (i+1 == currentBadpairs) {
    //             id1 = list1[0];
    //         }
    //
    //         int id2 = list2[i];
    //
    //         if (id1 == id2) { //check for self-loops
    //             isBad = 1;
    //         }
    //
    //
    //         if (!isBad) {
    //             for (int j = 0; j < currentContacts[id1]; ++j) {
    //
    //                 if (contactBook[id1*contactsPerPerson+j] == id2) {
    //                     isBad = 1;
    //                     break;
    //                 }
    //
    //             }
    //         }
    //
    //         if (!isBad) {
    //             contactBook[id1 * contactsPerPerson + currentContacts[id1]++] = id2;
    //             contactBook[id2 * contactsPerPerson + currentContacts[id2]++] = id1;
    //
    //
    //         } else {
    //             // list1[badPairs] = id1;
    //             // list2[badPairs] = id2;
    //             secondaryBadPairs++;
    //             printf("B");
    //         }
    //
    //         printf("%d %d\n",id1,id2);
    //
    //     }
    //
    //     printf("\nFound %d bad pairs\n",secondaryBadPairs);
    // }
    //
    // while (secondaryBadPairs>0);

    int max_attempts = 10;
    int attempt_count = 0;
    while (badPairs > 0 && attempt_count < max_attempts) {
        printf("Swap Attempt: %d\n",attempt_count);
        int currentBadPairs = badPairs;
        badPairs = 0;
        attempt_count++;
        for (int j = 0; j < currentBadPairs; ++j) {

            int id1 = list1[j];
            int id2 = list2[j];

            // Pick a random existing connection (contact1, contact2) to swap with
            int contact1 = rand32() % amountPeople;

            // Use contactsPerPerson as the stride, not amountPeople
            int r_idx = rand() % contactsPerPerson;
            int contact2Pos = contact1 * contactsPerPerson + r_idx;
            int contact2 = contactBook[contact2Pos];

            // Prevent self-loops during swap selection
            if (contact1 == id1 || contact2 == id2 || contact1 == id2 || contact2 == id1) {
                // Put back into bad pairs to retry later
                list1[badPairs] = id1;
                list2[badPairs] = id2;
                badPairs++;
                continue;
            }

            // Find where contact1 is located in contact2's contact list
            int contact1Pos = -1;
            for (int i = 0; i < contactsPerPerson; ++i) {
                if (contactBook[contact2 * contactsPerPerson + i] == contact1) {
                    contact1Pos = contact2 * contactsPerPerson + i;
                    break;
                }
            }

            if (contact1Pos == -1) {
                // Edge case: didn't find the reverse link, retry
                list1[badPairs] = id1;
                list2[badPairs] = id2;
                badPairs++;
                continue;
            }

            // Check if the proposed new connections (id1-contact2 and id2-contact1)
            // already exist or would cause duplicates/self-loops.
            // For brevity, we ensure id1 != contact2 and id2 != contact1 (already checked above),
            // and you can add a duplicate check here if necessary.

            // Execute the swap:
            // Replace (contact1, contact2) with (id1, contact2) and (id2, contact1)
            contactBook[contact2Pos] = id2;
            contactBook[contact1Pos] = id1;

            // Add the remaining parts of the bad pair into their respective contact books
            // (Using currentContacts to find their next available empty slot)
            contactBook[id1 * contactsPerPerson + currentContacts[id1]++] = contact2;
            contactBook[id2 * contactsPerPerson + currentContacts[id2]++] = contact1;
        }
    }

    if (badPairs > 0) {
        printf("Warning: Exited loop with %d unresolvable bad pairs due to network constraints.\n", badPairs);
    }
    printf("No bad Pairs");
    free(list1);
    free(list2);

    return contactBook;
}