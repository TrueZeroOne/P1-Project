#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "defines.h"
#include "contactCreation.h"


void writeToFile(FILE* file, int amountPeople, int contactsPerPerson, int** contacts) {
    for (int row = 0; row < amountPeople; row++) {
        for (int col = 0; col < contactsPerPerson; col++) {
            fprintf(file, "%d ", contacts[row][col]);
        }
        fprintf(file, "\n");
    }
}


person* createPopulation(FILE* file, int amountPeople, int contactsPerPerson) {
    person* array = malloc(sizeof(person)*amountPeople);

    for (int personNumber = 0; personNumber < amountPeople; ++personNumber) {
        array[personNumber].status = 0;

        array[personNumber].contacts = malloc(sizeof(int)*contactsPerPerson);

        for (int contactNumber = 0; contactNumber < contactsPerPerson; ++contactNumber) {

            fscanf(file,"%d", &array[personNumber].contacts[contactNumber]);
            printf("%d ", array[personNumber].contacts[contactNumber]);
        }
        printf("\n");

    }
    return array;

}

int** makeContacts(int amountPeople,int contactsPerPerson) {
    // lav et kæmpe liste / array med længde på amount people * contactPerperson

    int* stubs = malloc(sizeof(int)*amountPeople*contactsPerPerson);
    int stubTotal = amountPeople*contactsPerPerson;

    for (int personID = 0; personID < amountPeople; ++personID) {
        for (int stubCount = 0; stubCount < contactsPerPerson; ++stubCount) {

            stubs[personID*contactsPerPerson+stubCount] = personID;

        }

    }

    //Shuffle mega listen (Fisher yates)

    for (int i = stubTotal-1; i > 0 ; --i) {

        int j = rand()% (i+1);

        int temp = stubs[i];
        stubs[i] = stubs[j];
        stubs[j] = temp;
    }


    // Pair up (1 med 2, 3 med 4 osv...) = skaber liste1 og liste2
    int* list1 = malloc(sizeof(int)*stubTotal/2);
    int* list2 = malloc(sizeof(int)*stubTotal/2);

    for (int i = 0; i < stubTotal; i += 2) {
        list1[i/2] = stubs[i];
        list2[i/2] = stubs[i+1];
    }

    // check for bad pairs (self loop, eller duplicates)
    int noBadPairs;

    do {
        noBadPairs = 1;

        for (int pos = 0; pos < (stubTotal/2); ++pos) {
            for (int cmp = 0; cmp < (stubTotal/2); ++cmp) {

                if (pos != cmp && list1[pos] != list2[pos]) {
                    if (list1[pos]==list1[cmp] && list2[pos]==list2[cmp] ||
                        list1[pos]==list2[cmp] && list2[pos]==list1[cmp]) {

                        noBadPairs = 0;
                        int random = rand() % ((stubTotal/2)+1);

                        int temp = list1[random];
                        list1[random] = list1[pos];
                        list1[pos] = temp;

                    }
                }
            }
        }

    }while (noBadPairs);

    // Laves array [personID] [contactNumber]

    int** contactBook = malloc(sizeof(int*)*amountPeople);

    for (int i = 0; i < amountPeople; ++i) {
        contactBook[i] = malloc(sizeof(int)*contactsPerPerson);

        for (int j = 0; j < contactsPerPerson; j++) {
            contactBook[i][j] = -1;

        }
    }

    // MIg: kigger på liste1[i], finder personen i array, sætter contact til list2[i]

    for (int i = 0; i < (stubTotal/2); ++i) {

        int idMe = list1[i];
        int idFriend = list2[i];

        for (int contactPos = 0; contactPos < contactsPerPerson; ++contactPos) {
            if (contactBook[idMe][contactPos] == -1) {

                contactBook[idMe][contactPos] = idFriend;
                break;
            }

        }
        // Makker: kigger på liste2[i], finder personen i array, sætter contact til liste1[i]

        for (int contactPos = 0; contactPos < contactsPerPerson; ++contactPos) {
            if (contactBook[idFriend][contactPos] == -1) {

                contactBook[idFriend][contactPos] = idMe;
                break;
            }
        }
    }

    // så har vi en lang 2d liste med personer og deres kontakter

    return contactBook;
}

/*int** makeContacts(int amountPeople, int contactsPerPerson) {
    printf("forsøg\n");

    int** contacts = malloc(sizeof(int*) * amountPeople);
    for (int i = 0; i < amountPeople; i++) {
        contacts[i] = malloc(sizeof(int) * contactsPerPerson);
        for (int j = 0; j < contactsPerPerson; j++) {
            contacts[i][j] = -1;

        }

        int nabo1, nabo2;

        if (i == 0) nabo1 = amountPeople-1;
        else nabo1 = i-1;
        if (i == amountPeople-1) nabo2 = 0;
        else nabo2 = i+1;

        contacts[i][0] = nabo1;
        contacts[i][1] = nabo2;

    }

    // for (int row = 0; row < amountPeople; row++) {
    //     for (int col = 0; contacts[row][contactsPerPerson-1] == -1; col++) {
    //         if (contacts[row][col] == -1) {
    //             int try = 1;
    //             int count = 0;
    //             while (try) {
    //                 if (count > 50) exit(EXIT_FAILURE);
    //                 count++;
    //                 int random = rand() % amountPeople;
    //                 for (int other = 0; other < contactsPerPerson; other++) {
    //                     if (contacts[random][other] == row || random == row) {
    //                         break;
    //                     }
    //                     if (contacts[random][other] == -1) {
    //                         contacts[random][other] = row;
    //                         contacts[row][col] = random;
    //                         try = 0;
    //                         break;
    //                     }
    //                 }
    //             }
    //         }
    //     }
    //     printf("%d: ",row);
    //     for (int test = 0; test < contactsPerPerson; test++) {
    //         printf("%d ",contacts[row][test]);
    //     }
    //     printf("\n");
    // }

    for (int col = 2; col < contactsPerPerson; col++) {
        for (int row = 0; row < amountPeople; row++) {
            if (contacts[row][col] == -1) {
                int try = 1;
                int count = 0;
                while (try) {
                    if (count > 100) {
                        free(contacts);
                        return makeContacts(amountPeople,contactsPerPerson);
                    }
                    count++;
                    int random = rand() % amountPeople;
                    for (int other = 2; other < contactsPerPerson; other++) {
                        if (contacts[random][other] == row || random == row) {
                            break;
                        }
                        if (contacts[random][other] == -1) {
                            contacts[random][other] = row;
                            contacts[row][col] = random;
                            try = 0;
                            break;
                        }
                    }
                }
            }
        }
    //     printf("%d: ",col);
    //     for (int test = 0; test < amountPeople; test++) {
    //         printf("%2d ",contacts[test][col]);
    //     }
    //     printf("\n");
    }






    return contacts;

    /*for (int col = 0; col < contactsPerPerson; col++) {
        for (int row = 0; row < amountPeople; row++) {
            if (contacts[row][contactsPerPerson - 1] == -1) {
                while (contacts[rand()%amountPeople][contactsPerPerson] != -1) {

                }
            }
        }

} */


