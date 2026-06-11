#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

/*
Write a C function able to insert some registry data, in the correct position in an ordered list. Data include
the surname and the naöe of a person. Both fields are strings of characters of maximum length equal to 20. Use
the surname as the primary ordering key and the name as the secondary ordering key. The prototype of the function
is as following:

int list_insert_in_order(list_t** headP, char* surname, char* name);

It receives the reference to the list pointer of type list_t and the two strings storing surname and name. It
returns an integer value which is false when the person is already present in the list, and true when the
insertion operation suceeds. Define the list_t type, considering that, for each person, surname and name have to
be copied in new dynamically allocated and seperated fields.
*/

typedef struct list_s {
    char* surname;
    char* name;
    struct list_s* next;
} list_t;

list_t* create_list_t(char* name, char* surname) {
    list_t* n = malloc(sizeof(list_t));
    if (n == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    n->name = strdup(name);
    n->surname = strdup(surname);
    if (n->surname == NULL || n->name == NULL) {
        perror("strdup");
        exit(EXIT_FAILURE);
    }
    return n;
}

// Returns if a < b according to the rules of the question
int smaller(char* sname_a, char* name_a, char* sname_b, char* name_b) {
    return strcmp(sname_a, sname_b) < 0 || (strcmp(sname_a, sname_b) == 0 && strcmp(name_a, name_b) < 0);
}

int list_insert_in_order(list_t** headP, char* surname, char* name) {
    // Check if the person already exists
    list_t* curr = *headP;
    while (curr != NULL) {
        if (strcmp(curr->name, name) == 0 &&
            strcmp(curr->surname, surname) == 0) {
            return 0;
        }
        curr = curr->next;
    }

    // Create the new node
    list_t* n = create_list_t(name, surname);
    // Insert before the head if needed
    if (smaller(surname,  name, (*headP)->surname,(*headP)->name)) {
        n->next = *headP;
        *headP = n;
        return 1;
    }

    // Insert in the middle or end
    list_t* curr = *headP;
    while (curr->next != NULL && smaller(curr->next->surname, curr->next->name, surname, name))
        curr = curr->next;

    n->next = curr->next;
    curr->next = n;
    return 1;
}
