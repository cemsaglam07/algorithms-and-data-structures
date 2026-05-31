/*
Exercise 01 of Laboratory 00
given a list of words (stored in a file), it is required
to print out the number of times each word appears in a
text (stored in a second file).

Extend this program with dynamic allocation, i.e.
dynamically allocate an array of structures to store
the list of words read from file and their absolute
frequency.

The number of words stored in the second file is specified
on the first row of the file itself, for example:

3
watch
words
become

Refine the C structure as

typedef struct {
    char *word;
    int occurrences;
} index_t;
*/

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

typedef struct index_t {
    char* word;
    int occurrences;
} index_t;

char* str_duplicate(const char *s) {
    char* copy = malloc(strlen(s) + 1);
    if (copy == NULL) {
        perror("malloc error");
        exit(EXIT_FAILURE);
    }
    strcpy(copy, s);
    return copy;
}

void read_words(char* filename, index_t** words_ptr, int* n_ptr) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file %s.\n", filename);
        exit(EXIT_FAILURE);
    }
    int n;
    if (fscanf(fp, "%d", &n) != 1) {
        printf("Error reading number of words.\n");
        exit(EXIT_FAILURE);
    }
    index_t* words = malloc(n * sizeof(index_t));
    if (words == NULL) {
        printf("Memory allocation error.\n");
        exit(EXIT_FAILURE);
    }

    char tmp_word[101];
    for (int i = 0; i < n; i++) {
        if (fscanf(fp, "%100s", tmp_word) != 1) {
            printf("Error reading word %d.\n", i + 1);
            exit(EXIT_FAILURE);
        }
        words[i].word = str_duplicate(tmp_word);
        words[i].occurrences = 0;
    }
    fclose(fp);
    *words_ptr = words;
    *n_ptr = n;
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

void read_text(char *name, index_t words[], int n) {
	FILE *fp = fopen(name, "r");
	if (fp == NULL) {
		printf("Error opening file %s.\n", name);
		exit(EXIT_FAILURE);
	}
	char tmp_word[101];
	while (fscanf(fp, "%100s", tmp_word) != EOF) {
		for (int i = 0; i < n; i++) {
			if (is_equal(tmp_word, words[i].word) == 1) {
				words[i].occurrences++;
			}
		}
	}
	fclose(fp);
}

void display_index(index_t words[], int n) {
	for (int i = 0; i < n; i++) {
		printf("%s - %d occurrence(s)\n", words[i].word, words[i].occurrences);
	}
}

int main(int argc, char *argv[]) {
	if (argc < 3) {
		printf("Run as: %s <text_file> <word_file>\n", argv[0]);
		return EXIT_FAILURE;
	}
    index_t* words;
	int n;
	read_words(argv[2], &words, &n);
	read_text(argv[1], words, n);
	display_index(words, n);
    for (int i = 0; i < n; i++) {
        free(words[i].word);
    }
    free(words);
	return EXIT_SUCCESS;
}




