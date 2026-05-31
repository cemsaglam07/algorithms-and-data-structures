/* A first file stores a text with an undefined number of rows.
Each row is shorter than 100 characters.
A second file stores a list of words.
Each word is shorter than 20 characters, and the number of words
is at most equal to 100.

Write a program that counts the number of times each word stored in the
second file appears in the text stored in the first file.

Once the file has been read, the program has to print out (on the standard
output) each word with its absolute frequency, i.e., the number of
times it appears in the text.

Both files have to be read just once.
Capital and small letters have to be considered as equivalent, e.g.,
"word" and "WORD" and "WoRd" are considered as equivalent.

Example
-------

Let the first file be the following one:

Watch your thoughts ; they become words .
Watch your words ; they become actions .
Watch your actions ; they become habits .
Watch your habits ; they become character .
Watch your character ; it becomes your destiny .
Lao-Tze

and the second file the following one:

watch
words
become

The program has to print-out:

watch - 5 occurrence(s)
words - 2 occurrence(s)
become - 4 occurrence(s)

Observation
-----------

The number of words in the second file is unknown.
Which are the options that we have to define the data structure storing them?
Notice that several more options are going to be introduced during the course.
*/

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

typedef struct {
	char word[21];
	int occurrences;
} index_t;

void read_words(char *name, index_t index[], int* num_ptr) {
	FILE* fp = fopen(name, "r");;
	if (fp == NULL) {
		printf("Error opening file %s.\n", name);
		exit(EXIT_FAILURE);
	}

	int i = 0;
	while (i < 100 && fscanf(fp, "%s", index[i].word) != EOF) {
		index[i++].occurrences = 0;
	}
	*num_ptr = i;
	fclose(fp);
	return;
}

int is_equal(char *str1, char *str2) {
	if (strlen(str1) != strlen(str2)) {
		return 0;
	}
	for (int i = 0; i < strlen(str1); i++) {
		if (tolower(str1[i]) != tolower(str2[i])) {
			return 0;
		}
	}
	return 1;
}

void read_text(char *name, index_t index[], int n) {
	FILE *fp = fopen(name, "r");
	if (fp == NULL) {
		printf("Error opening file %s.\n", name);
		exit(EXIT_FAILURE);
	}
	char word[101];
	int i = 1;
	while (fscanf(fp, "%s", word) != EOF) {
		for (int j = 0; j < n; j++) {
			if (is_equal(word, index[j].word) == 1) {
				index[j].occurrences++;
			}
		}
		i++;
	}
	fclose(fp);
}

void display_index(index_t index[], int n) {
	for (int i = 0; i < n; i++) {
		printf("%s - %d occurrence(s)\n", index[i].word, index[i].occurrences);
	}
}

int main(int argc, char *argv[]) {
	index_t index[100];
	int n;
	if (argc < 3) {
		printf("Run as: %s <text_file> <word_file>\n", argv[0]);
		return EXIT_FAILURE;
	}
	read_words(argv[2], index, &n);
	read_text(argv[1], index, n);
	display_index(index, n);
	return EXIT_SUCCESS;
}




