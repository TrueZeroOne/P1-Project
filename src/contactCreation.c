#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <time.h>
#include "defines.h"
#include "contactCreation.h"


/**
 * Generate contacts for every person.
 * The contacts are randomly* generated and each contact goes both ways, and no double pairings or self-pairings exist.
 * The function currently doesn't account for families or friends etc..
 * The function can possible create disconnected groups (though the chance is minimal, but something to keep in mind).
 * @param amountPeople The amount of people in the simulation.
 * @param contactsPerPerson The amount of contacts per person.
 */
int* makeContacts(int amountPeople,int contactsPerPerson) {

    // Create a massive list (1D) consisting of every person (their ID) written out x (contactsPerPerson) amount of times.

    int stubTotal = amountPeople * contactsPerPerson; // stubs being each person ballots for drawing pairs
    if (stubTotal%2 == 1) stubTotal--; // In case of odd amount of stubs the last is removed
    int* stubs = malloc(sizeof(int) * stubTotal);
    if (stubs == NULL) {
        printf("Could not allocate memory for stubs");
        exit(EXIT_FAILURE);
    }

    // Goes through each person and adds their stubs based on contacts per person,
    // Keeping track of how many have already been added for each person
    for (int personID = 0; personID < amountPeople; ++personID) {
        for (int stubCount = 0; stubCount < contactsPerPerson; ++stubCount) {
            if (personID*contactsPerPerson + stubCount > stubTotal-1) { // For if it is the last stub in the list when the stub total is odd. We omit the last stub to keep it even
                continue;
            }
            stubs[personID * contactsPerPerson + stubCount] = personID;

        }
    }

    // Shuffle the stub-array using Fisher-Yates:
    // Goes from the back (to the front) and each stub is randomly* switched with another
    for (int i = stubTotal-1; i > 0 ; --i) {

        int j = rand32()% (i+1);

        int temp = stubs[i];
        stubs[i] = stubs[j];
        stubs[j] = temp;
    }


    // Pairs up the stubs (1 with 2, 3 with 4 etc...).
    // Creates two lists: list1 and list2 (meaning list1[0] is paired with list2[0])
    int* list1 = malloc(sizeof(int)*stubTotal/2);
    int* list2 = malloc(sizeof(int)*stubTotal/2);
    if (list1 == NULL || list2 == NULL) {
        printf("Could not allocate memory for list1 or list2");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < stubTotal; i += 2) {
        list1[i/2] = stubs[i];
        list2[i/2] = stubs[i+1];
    }

    free(stubs);

    // Array with each persons contacts. The contacts of a given person is found:
    // PersonID * contactsPerPerson + the number of the contact (0 - contactsPerPerson)
    int* contactBook = malloc(sizeof(int)*stubTotal);
    if (contactBook == NULL) {
        printf("Could not allocate memory for contactBook");
        exit(EXIT_FAILURE);
    }

    // Keeps track of the current amount of contacts each person has.
    // Calloc is used to ensure everyone starts at 0.
    int* currentContacts = calloc(amountPeople,sizeof(int));
    if (currentContacts == NULL) {
        printf("Could not allocate memory for currentContacts");
        exit(EXIT_FAILURE);
    }

    // Initial pairing round:
    // We check whether each pair is valid (not self-loop or duplicate)
    // In case it is valid: it is saved to contactBook
    // In case it is NOT valid: saved to the front of list1 and list2 to fix in later rounds

    int isBad; // used as 1 = TRUE, O = False
    int badPairs = 0; // counter for badpairs

    for (int i = 0; i < (stubTotal/2); ++i) {
        isBad = 0;

        // Save pairs id, for ease of use
        int id1 = list1[i];
        int id2 = list2[i];

        if (id1 == id2) { // check for self-loops
            isBad = 1;
        }

        //if not already bad (self-loop) checks for duplicates.
        //By checking through id1 already existing contacts, to see whether id2 is already there
        if (!isBad) {
            for (int j = 0; j < currentContacts[id1]; ++j) {

                if (contactBook[id1*contactsPerPerson+j] == id2) {
                    isBad = 1;
                    break; //Stops looking if duplicate is found
                }

            }
        }

        // The pair is valid:
        // The pairing is registered in both contacts ID
        if (!isBad) {
            contactBook[id1 * contactsPerPerson + currentContacts[id1]++] = id2;
            contactBook[id2 * contactsPerPerson + currentContacts[id2]++] = id1;


        // The pair is NOT valid (bad):
        // The bad pairs are saved in the beginning of list1 and list2 (which will not be used again, and to save space
        // The badPair counter here acts as the pair's position in the arrays.
        } else {
            list1[badPairs] = id1;
            list2[badPairs] = id2;
            badPairs++;
        }
    }

    // printf("\nFound %d bad pairs\n\n",badPairs);

    // Subsequent pairing round to fix bad pairs:
    // Finds a good pair for each bad pair, sees whether a swicth between them is valid
    // If valid: Switches them
    // If NOT valid: bad pair is still saved, and is paired up again in the next iteration

    // Keeps track of attempts to fix, a limit it defined as a failsafe to stop
    int max_attempts = 10;
    int attempt_count = 0;

    // Runs through the following while there are bad pairs and the limit has not been hit
    while (badPairs > 0 && attempt_count < max_attempts) {

        int currentBadPairs = badPairs; // Saves badPairs, so it can be used as the counter
        badPairs = 0;
        attempt_count++;

        for (int j = 0; j < currentBadPairs; ++j) {

            // Saves bad pair[j]
            int id1 = list1[j];
            int id2 = list2[j];

            // Pick a random existing good pair (contact1, contact2) to swap with
            int contact1 = rand32() % amountPeople; //Pick a random person (contact1)
            int contact2Pos = contact1 * contactsPerPerson; //Gets the position of their first contact
            int contact2 = contactBook[contact2Pos];// Saves the contacts ID

            // Checks whether a swap would even do anything (the two swapped are the same)
            // Checks whether a swap would result in a self-loop
            if (contact1 == id1 || contact2 == id2 || contact1 == id2 || contact2 == id1) {
                // Saved again as bad pair
                list1[badPairs] = id1;
                list2[badPairs] = id2;
                badPairs++;
                continue; // Goes to the next bad pair
            }

            // Find where contact1 is located in contact2's contact list
            int contact1Pos = -1;
            for (int i = 0; i < contactsPerPerson; ++i) {
                // Goes through contact2's contact until it finds contact1
                if (contactBook[contact2 * contactsPerPerson + i] == contact1) {
                    contact1Pos = contact2 * contactsPerPerson + i;
                    break;
                }
            }
            // Failsafe: didn't find the reverse link, retry
            if (contact1Pos == -1) {
                list1[badPairs] = id1;
                list2[badPairs] = id2;
                badPairs++;
                continue;
            }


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

    // Failsafe: in case limit is hit, and bad pairs still exists, in which case the program stops
    if (badPairs > 0) {
        printf("Warning: Exited loop with %d unresolvable bad pairs due to network constraints.\n", badPairs);
        exit(EXIT_FAILURE);
    }

    free(list1);
    free(list2);
    free(currentContacts);

    return contactBook;
}

/**
 * Loops through all people setting their infection status and copying their contacts over from the contact array.
 * @param amountPeople The amount of people in the simulation
 * @param contactsPerPerson The amount of contacts per person
 * @param contacts The list of all contacts
 * @return An array or the struct Person with their information filled out.
 */
person* makePeople(int amountPeople, int contactsPerPerson, int* contacts, int* isolationList) {

    person* peopleArray = malloc (sizeof(person) * amountPeople);
    if (peopleArray == NULL) {
        printf("Could not allocate memory for peopleArray");
        exit(EXIT_FAILURE);
    }
    int isolationNumber = contactsPerPerson/3 >= 2 ? contactsPerPerson/3 : 2;
    for (int contactNumber = 0; contactNumber < amountPeople; ++contactNumber) {
        peopleArray[contactNumber].status = susceptible;

        peopleArray[contactNumber].contacts = malloc(sizeof(int) * contactsPerPerson);
        peopleArray[contactNumber].isolations = malloc(sizeof(int) * isolationNumber);
        if (peopleArray[contactNumber].contacts == NULL || peopleArray[contactNumber].isolations == NULL) {
            printf("Could not allocate memory for person %ds contacts or isolation list", contactNumber);
            exit(EXIT_FAILURE);
        }
        for (int i = 0; i < contactsPerPerson; ++i) {
            peopleArray[contactNumber].contacts[i] = contacts[contactNumber * contactsPerPerson + i];
            if (i < isolationNumber ) {
                peopleArray[contactNumber].isolations[i] = isolationList[contactNumber * isolationNumber + i];
            }
        }
    }
    free(contacts);
    return peopleArray;
}