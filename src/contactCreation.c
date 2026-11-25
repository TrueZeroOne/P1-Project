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

    int secondaryBadPairs = 0;
    int currentBadpairs = badPairs;

    do {
        currentBadpairs -= secondaryBadPairs;
        secondaryBadPairs = 0;

        for (int i = 0; i < currentBadpairs; ++i) {

            isBad = 0;

            int id1 = list1[i+1];
            if (i+1 == currentBadpairs) {
                id1 = list1[0];
            }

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
                // list1[badPairs] = id1;
                // list2[badPairs] = id2;
                secondaryBadPairs++;
                printf("B");
            }

            printf("%d %d\n",id1,id2);

        }

        printf("\nFound %d bad pairs\n",secondaryBadPairs);
    }

    while (secondaryBadPairs>0);

    free(list1);
    free(list2);




    return  contactBook;
}

