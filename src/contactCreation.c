#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#include "defines.h"
#include "contactCreation.h"

person* makePeople(settings, int* contacts);

/**
 * Creation of contacts.
 *
 * Every person has a specified amount of contacts, the contact goes both ways.
 * 1 <-> 2 3 <-> 4 and so on.
 *
 * First all possible contact points (stubs) are made. the amount of contacts per person times the amount of people.
 * Then they are shuffled. And each stub are paired up with the one next to them.
 * Then they get checked. if they exist or if they are a contact with themselves then they get saved and dealt with.
 * The bad pairs from before are then swaped with another pair from the ones already accepted and checked again.
 * The contacts are assigned to the array of the person struct and every person gets made with their other information.
 *
 */

/**
 * Generate contacts for every person.
 * The contacts are randomly* generated and each contact goes both ways, and no double pairings or self-pairings exist.
 * The function currently doesn't account for families or friends etc.
 * The function can possibly create disconnected groups (though the chance is minimal, but something to keep in mind).
 * @param settings Settings for the simulation.
 */
person* makeContacts(settings settings) {

    // Create a massive array (1D) consisting of:
    // Every person (their ID) written out x (contactsPerPerson) amount of times.

    int stubTotal = settings.amountOfPeople * settings.contactsPerPerson; // Stubs being each person ballots for drawing pairs
    if (stubTotal % 2 == 1) stubTotal--; // In case of odd amount of stubs, the last is removed
    int* stubs = malloc(sizeof(int) * stubTotal);
    if (stubs == NULL) {
        printf("Could not allocate memory for stubs");
        exit(EXIT_FAILURE);
    }

    // Goes through each person and adds their stubs based on contacts per person,
    // Keeping track of how many have already been added for each person
    for (int personID = 0; personID < settings.amountOfPeople; ++personID) {
        for (int stubCount = 0; stubCount < settings.contactsPerPerson; ++stubCount) {
            // For if it is the last stub in the array when the stub total is odd. We omit the last stub to keep it even
            if (personID*settings.contactsPerPerson + stubCount > stubTotal - 1) {
                continue;
            }

            stubs[personID * settings.contactsPerPerson + stubCount] = personID;
        }
    }

    // Shuffle the stub-array using Fisher-Yates:
    // Goes from the back (to the front) and each stub is randomly switched with another
    for (int i = stubTotal - 1; i > 0 ; --i) {

        const unsigned int j = rand32()% (i + 1);

        const int temp = stubs[i];
        stubs[i] = stubs[j];
        stubs[j] = temp;
    }

    // Pairs up the stubs (1 with 2, 3 with 4 etc...).
    // Creates two arrays: member1 and member2 (meaning member1[0] is paired with member2[0])
    int* member1 = malloc(sizeof(int) * stubTotal/2);
    int* member2 = malloc(sizeof(int) * stubTotal/2);
    if (member1 == NULL || member2 == NULL) {
        printf("Could not allocate memory for member1 or member2");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < stubTotal; i += 2) {
        member1[i/2] = stubs[i];
        member2[i/2] = stubs[i+1];
    }
    free(stubs);

    // Array with each person's contacts. The contacts of a given person is found:
    // PersonID * contactsPerPerson + the number of the contact (0 to contactsPerPerson)
    int* contactBook = malloc(sizeof(int) * stubTotal);
    if (contactBook == NULL) {
        printf("Could not allocate memory for contactBook");
        exit(EXIT_FAILURE);
    }

    // Keeps track of the current amount of contacts each person has.
    // Calloc is used to ensure everyone starts at 0
    int* currentContacts = calloc(settings.amountOfPeople, sizeof(int));
    if (currentContacts == NULL) {
        printf("Could not allocate memory for currentContacts");
        exit(EXIT_FAILURE);
    }

    // Initial pairing round:
    // We check whether each pair is valid (not self-loop or duplicate)
    // In case it is valid: it is saved to contactBook
    // In case it is NOT valid: saved to the front of member1 and member2 to fix in later rounds
    unsigned int badPairs = 0; // Counter for bad pairs

    for (int i = 0; i < (stubTotal/2); ++i) {
        int isBad = 0; // Used as 1 = TRUE, O = False

        // Save pairs id, for ease of use
        const int id1 = member1[i];
        const int id2 = member2[i];

        if (id1 == id2) { // Check for self-loops
            isBad = 1;
        }

        // If not already bad (self-loop) checks for duplicates.
        // By checking through id1 already existing contacts, to see whether id2 is already there
        if (!isBad) {
            for (int j = 0; j < currentContacts[id1]; ++j) {

                if (contactBook[id1 * settings.contactsPerPerson + j] == id2) {
                    isBad = 1;
                    break; // Stops looking if duplicate is found
                }

            }
        }

        // The pair is valid:
        // The pairing is registered in both contacts ID
        if (!isBad) {
            contactBook[id1 * settings.contactsPerPerson + currentContacts[id1]++] = id2;
            contactBook[id2 * settings.contactsPerPerson + currentContacts[id2]++] = id1;

        // The pair is NOT valid (bad):
        // The bad pairs are saved in the beginning of member1 and member2 (Won't be used again, and to save space)
        // The badPair counter here acts as the pair's position in the arrays.
        } else {
            member1[badPairs] = id1;
            member2[badPairs] = id2;
            badPairs++;
        }
    }

    // Subsequent pairing round to fix bad pairs:
    // Finds a good pair for each bad pair, sees whether a switch between them is valid
    // If valid: Switches them
    // If NOT valid: bad pair is still saved, and is paired up again in the next iteration

    // Keeps track of attempts to fix, a limit it defined as a failsafe to stop
    const unsigned int max_attempts = 10;
    unsigned int attempt_count = 0;

    // Runs through the following while there are bad pairs and the limit has not been hit
    while (badPairs > 0 && attempt_count < max_attempts) {

        const unsigned int currentBadPairs = badPairs; // Saves badPairs, so it can be used as the counter
        badPairs = 0;
        attempt_count++;

        for (int j = 0; j < currentBadPairs; ++j) {

            // Saves bad pair[j]
            const int id1 = member1[j];
            const int id2 = member2[j];

            // Pick a random existing good pair (contact1, contact2) to swap with
            const int contact1 = rand32() % settings.amountOfPeople; // Pick a random person (contact1)
            const int contact2Pos = contact1 * settings.contactsPerPerson; // Gets the position of their first contact
            const int contact2 = contactBook[contact2Pos]; // Saves the contacts ID

            // Checks whether a swap would even do anything (the two swapped are the same)
            // Checks whether a swap would result in a self-loop
            if (contact1 == id1 || contact2 == id2 || contact1 == id2 || contact2 == id1) {
                // Saved again as bad pair
                member1[badPairs] = id1;
                member2[badPairs] = id2;
                badPairs++;
                continue; // Goes to the next bad pair
            }

            // Find where contact1 is located in contact2's contact array
            int contact1Pos = -1;
            for (int i = 0; i < settings.contactsPerPerson; ++i) {
                // Goes through contact2's contact until it finds contact1
                if (contactBook[contact2 * settings.contactsPerPerson + i] == contact1) {
                    contact1Pos = contact2 * settings.contactsPerPerson + i;
                    break;
                }
            }

            // Failsafe: didn't find the reverse link, retry
            if (contact1Pos == -1) {
                member1[badPairs] = id1;
                member2[badPairs] = id2;
                badPairs++;
                continue;
            }

            // Replace (contact1, contact2) with (id1, contact2) and (id2, contact1)
            contactBook[contact2Pos] = id2;
            contactBook[contact1Pos] = id1;

            // Add the remaining parts of the bad pair into their respective contact books
            // (Using currentContacts to find their next available empty slot)
            contactBook[id1 * settings.contactsPerPerson + currentContacts[id1]++] = contact2;
            contactBook[id2 * settings.contactsPerPerson + currentContacts[id2]++] = contact1;
        }
    }

    // Failsafe: in case limit is hit, and bad pairs still exists, in which case the program stops
    if (badPairs > 0) {
        printf("Exited loop with %d unresolvable bad pairs due to network constraints. "
               "Unable to continue.\n", badPairs);
        exit(EXIT_FAILURE);
    }
    free(member1);
    free(member2);
    free(currentContacts);
    return makePeople(settings, contactBook);
}

/**
 * Loops through all people setting their infection status and copying their contacts over from the contact array.
 * @param settings Settings for the simulation
 * @param contacts The array of all contacts
 * @return An array or the struct Person with their information filled out.
 */
person* makePeople(settings settings, int* contacts) {

    person* peopleArray = malloc (sizeof(person) * settings.amountOfPeople);
    if (peopleArray == NULL) {
        printf("Could not allocate memory for peopleArray");
        exit(EXIT_FAILURE);
    }

    for (int contactNumber = 0; contactNumber < settings.amountOfPeople; ++contactNumber) {
        peopleArray[contactNumber].status = susceptible;
        peopleArray[contactNumber].immunityLeft = 0;
        peopleArray[contactNumber].vaccinated = 0;
        peopleArray[contactNumber].contacts = malloc(sizeof(int) * settings.contactsPerPerson);
        if (peopleArray[contactNumber].contacts == NULL) {
            printf("Could not allocate memory for person %ds contactarray", contactNumber);
            exit(EXIT_FAILURE);
        }
        for (int i = 0; i < settings.contactsPerPerson; ++i) {
            peopleArray[contactNumber].contacts[i] = contacts[contactNumber * settings.contactsPerPerson + i];
        }
    }
    free(contacts);
    return peopleArray;
}