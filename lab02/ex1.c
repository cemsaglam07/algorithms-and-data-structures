/*
A file has the following format:
- the first row contains an integer number n
- the following n rows store a string (each string is terminated
  by a '\n' character).
The longest string included in the file is 100 character long but
the average string length is much smaller (e.g., 10 characters).

A C program receives two file names on the command line (input and
output file names).
The first file has the format previously specified.
The program:
1) reads the content of the first (input) file and stores all strings
   into a dynamic data structure
2) orders the strings in alphabetic order
3) stores the strings in the second (output) file.
   The output file has the same format of the input one.

Write two versions of the program:

- Version A
  It stores words in an 1D dynamic array of structures including
  a dynamically allocated string:

  struct string {
	char *str;
  };

- Version B
  It stores the words in a dynamic matrix:

  char **mat;

  In this second version, is it necessary to swap the actual strings
  or is it sufficient to swap pointers to strings?

Example
-------

The following is an example of the input file:

10
this
is
an
example
of
file
used
to
order
strings

and the following is the corresponding output file:

10
an
example
file
is
of
order
strings
this
to
used
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct string_s {
	char *str;
} string_t;

string_t* readInput(char *name, int *n_ptr) {
	FILE* fp = fopen(name, "r");
	if (fp == NULL) {
		printf("Error opening the file %s.\n", name);
		exit(EXIT_FAILURE);
	}
	int n;
	if (fscanf(fp, "%d", &n) == EOF) {
		printf("Error opening the file %s.\n", name);
		exit(EXIT_FAILURE);
	}
	*n_ptr = n;

	string_t *v = (string_t*) malloc(n * sizeof(string_t));
	if (v == NULL) {
		printf("Memory allocation error.\n");
		exit(EXIT_FAILURE);
	}

	int i = 0;
	char word[102];
	while (fscanf(fp, "%s", word) && i < n) {
		v[i].str = (char *)malloc((strlen(word) + 1) * sizeof(char));
		if (v[i].str == NULL) {
			printf("Memory allocation error.\n");
			exit(EXIT_FAILURE);
		}
		strcpy(v[i++].str, word);
	}
	fclose(fp);
	return v;
}

// Insertion sort
void sortDMat(string_t *v, int num) {
	for (int i = 1; i < num; i++) {
		string_t ptr = v[i];
		int j = i;
		while (--j >= 0 && strcmp(ptr.str /* ptr */, v[j].str) < 0) {
			v[j + 1] = v[j];
		}
		v[j + 1] = ptr;
	}
}

void writeOutput(char *filename, string_t *v, int num) {
	FILE *fp = fopen(filename, "w");
	if (fp == NULL) {
		printf("Error opening the output file.\n");
		exit(EXIT_FAILURE);
	}
	fprintf(fp, "%d\n", num);
	for (int i = 0; i < num; i++)
		fprintf(fp, "%s\n", v[i].str);
	fclose(fp);
}

int main(int argc, char *argv[]) {
	if (argc < 3) {
		printf("Run as: %s <input_file> <output_file>\n", argv[0]);
		return EXIT_FAILURE;
	}
	int num;
	string_t* v = readInput(argv[1], &num);
	sortDMat(v, num);
	writeOutput(argv[2], v, num);
	for (int i = 0; i < num; i++) {
		free(v[i].str);
	}
	free(v);
	return EXIT_SUCCESS;
}
