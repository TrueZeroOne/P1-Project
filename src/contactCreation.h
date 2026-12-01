#ifndef CONTACT_CREATION_H
#define CONTACT_CREATION_H

int* makeContacts(int amountPeople, int contactsPerPerson);
person* makePeople(int amountPeople, int contactsPerPerson, int* contacts, int* isolationList);

#endif