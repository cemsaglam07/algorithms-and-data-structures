/*
A text of unknown length, but whose rows are limited to 1000
characters, is stored in a file.

Write a C application able to evaluate the absolute frequency of all
strings which appear in the file.

More specifically the program has to:
* Receive on the command line two file names (the input and the output
  file, respectively).
* Read the input file and store all words in a list.
  Each node of the list must contain the string and its absolute
  frequency within the input file.
  Capital and small letters have to be considered as equivalent
  (i.e., "WORD", "Word", and "word" are the same string).
* Store the list into the output file.

The list may be manipulated using three different methods:
A. Head insertions.
   The order of the strings in the input file will be inverted in the list.
B. Tail insertions (using a list with a tail pointer with or without a
   circular implementation).
   The order of the strings in the input file will be maintained in the list.
C. Ordered insertion (into an ordered list).
   The strings in the input file will be ordered alphabetically in the list.
You can choose to implement version A, B, or C or all of them.

Example
-------

This is a correct input file

Mi illumino di immenso
Illumino di immenso
Di immenso
IMMENSO

The output file has to be the following (order depends on the type of
the list selected):

immenso 4
di 3
illumino 2
Mi 1
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct word_t {
	char *word;
	int freq;
	struct word *next;
} word_t;

int is_equal(char *a, char *b) {
	if (strlen(a) != strlen(b))
		return 0;
	for (int i = 0; i < strlen(a); i++) {
		if (tolower(a[i]) != tolower(b[i]))
			return 0;
	}
	return 1;
}

word_t* findWord(word_t* head, char *word) {
	word_t* curr = head;
	while (curr != NULL) {
		if (is_equal(word, curr->word))
			return curr;
		curr = curr->next;
	}
	return NULL;
}

word_t* push(word_t* head, char* buffer) {
	word_t* newP = malloc(1 * sizeof(word_t));
	if (newP == NULL) {
		printf("Allocation Error.\n");
		exit(EXIT_FAILURE);
	}
	newP->word = malloc((strlen(buffer) + 1) * sizeof(char));
	if (newP->word == NULL) {
		printf("Allocation Error.\n");
		exit(EXIT_FAILURE);
	}
	strcpy(newP->word, buffer);
	newP->freq = 1;
	newP->next = head;
	return newP;
}


word_t* listCreate(FILE *fp) {
	word_t* head; 
	char buffer[101];
	while (fscanf(fp, "%s", buffer) != EOF) {
		word_t* tmpP = findWord(head, buffer);
		if (tmpP != NULL) {
			tmpP->freq++; // If the word exists, increment the freq
		} else {
			head = push(head, buffer); // If new word, append to the list.
		}
	}
	return head;
}

void printList(word_t* head, FILE* fp) {
	word_t* tmpP = head;
	while (tmpP != NULL) {
		fprintf(fp, "%s %d\n", tmpP->word, tmpP->freq);
		tmpP = tmpP->next;
	}
}

void cleanUp(word_t *head) {
	word_t* curr = head;
	word_t* next;
	while (curr != NULL) {
		next = curr->next;
		free(curr);
		curr = next;
	}
	head = NULL;
}

int main(int argc, char *argv[]) {
	if (argc != 3) {
		printf("Use as: %s <input> <output>\n", argv[0]);
		exit(EXIT_FAILURE);
	}
	FILE* fin = fopen(argv[1], "r");
	FILE* fout = fopen(argv[2], "w");
	if (fin == NULL || fout == NULL) {
		printf("Error opening files.\n");
		exit(EXIT_FAILURE);
	}
	word_t* head = listCreate(fin);
	printList(head, fout);
	fclose(fin);
	fclose(fout);
	cleanUp(head);
	return EXIT_SUCCESS;
}
