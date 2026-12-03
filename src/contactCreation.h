#ifndef CONTACT_CREATION_H
#define CONTACT_CREATION_H

int* makeContacts(const unsigned int amountOfPeople, const unsigned int contactsPerPerson);
person* makePeople(const unsigned int amountOfPeople, const unsigned int contactsPerPerson, int* contacts);

#endif