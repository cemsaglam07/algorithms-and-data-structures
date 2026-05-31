/*
A matrix of strings is stored in a file with the following format:

R C
string_1_1 string_1_2 string_1_3 ... string_1_C
...
string_R_1 string_R_2 string_R_3 ... string_R_C

where R and C are integers, representing the number of rows and
columns of the matrix, and string_i_j are the strings stored in
the matrix.
Each string is at most 20 characters long.
Notice that strings on each row are already alphabetically ordered.

Write a C program able to "merge" all strings in the matrix in a
single array of strings, i.e., to store all strings of the matrix
in a unique array containing all strings alphabetically ordered.

Notice that:
1. the array has a number of elements equal to RxC, and
   each element contains a string
2. as the strings on each row of the matrix are already ordered,
   strings do not need to be re-ordered completely to generate the
   final array.
   See the "suggestions" for further details.

The result has to be stored in an output file, which contains
the total number of strings on the first row, and all string in the
following lines.

Example
-------

The following is an example of input file:

4 3
milano torino venezia
bari genova taranto
firenze napoli roma
bologna cagliari palermo

and the following is the corresponding output file:

12
bari
bologna
cagliari
firenze
genova
milano
napoli
palermo
roma
taranto
torino
venezia

Suggestions
-----------

- The dynamic matrix has to be defined as:
  char ***mat;
  Allocate it accordingly:
  - first, allocate the column of pointers to pointers to characters
  - then, allocate the rows of pointers to characters
  - finally, allocate the strings.

- The "strdup" function can be used to avoid string allocation.

- To merge two "already ordered" array it is possible to use a "merge"
  algorithm which is much more efficient than a sorting algorithm.

  Merge uses the following scheme.

  1. Let us suppose A and B are two ordered arrays that have to be
	 merged into array C.
  2. Set a=0 and b=0 and c=0
  3. As A is sorted A[a] is the smallest element within A.
	 As B is sorted B[b] is the smallest element within B.
	 Then, the smallest element between A[a] and B[b] is the smallest
	 overall, and it can be copied into array C before any other
	 element.
	 That is:

	 if (A[a]<B[b]) {
	   C[c]=A[a]; a++;
	 } else {
	   C[c]=B[b]; b++;
	 }
	 c++;

  4. After that, repeat all steps from step 3, until all elements
	 within A OR  B have been copied into C.
  5. At this point, copy the remaining element of A OR B (the one with
	 remaining elements) into C.

  Notice that merge has a linear time cost whereas sorting is linearithmic or
  quadratic.
  In this case, it is sufficient to "merge" all rows of the matrix (i.e.,
  array of strings) in a single array of strings.
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

char*** read_file(int *Rptr, int *Cptr) {
	char word[21];
	printf("Input file name: ");
	scanf("%s", word);
	FILE* fp = fopen(word, "r");
	if (fp == NULL) {
		printf("Error opening the input file.\n");
		exit(EXIT_FAILURE);
	}
	
	int r, c;
	fscanf(fp, "%d %d", &r, &c);
	char*** mx = (char ***)malloc(r * sizeof(char **));
	if (mx == NULL) {
		printf("Memory allocation error.\n");
		exit(EXIT_FAILURE);
	}
	for (int i = 0; i < r; i++) {
		mx[i] = (char **)malloc(c * sizeof(char *));
		if (mx[i] == NULL) {
			printf("Memory allocation error.\n");
			exit(EXIT_FAILURE);
		}
	}

	for (int i = 0; i < r; i++) {
		for (int j = 0; j < c; j++) {
			fscanf(fp, "%s", word);
			// The program said each row was already ordered.
			if ((j > 0) && (strcmp(mx[i][j - 1], word) > 0)) {
				printf("Error: row %d NOT sorted.\n", i + 1);
				exit(EXIT_FAILURE);
			}
			mx[i][j] = strdup(word);
			if (mx[i][j] == NULL) {
				printf("Memory allocation error.\n");
				exit(EXIT_FAILURE);
			}
		}
	}
	fclose(fp);
	*Rptr = r;
	*Cptr = c;
	return mx;
}

char **merge_matrix(char ***matrix, int R, int C) {
	char** array = (char **)malloc(R * C * sizeof(char *));
	int* idx = (int *)calloc(R, sizeof(int));
	if (array == NULL || idx == NULL) {
		printf("Memory allocation error.\n");
		exit(EXIT_FAILURE);
	}
	int i, j, min_idx;
	char *min_word; // current smallest string among all candidates
	int i = 0;
	while (i < R * C) {
		min_idx = -1;
		min_word = NULL;
		for (j = 0; j < R; j++) {
			if (idx[j] < C && (min_idx == -1 || strcmp(matrix[j][idx[j]], min_word) < 0)) {
				min_idx = j;
				min_word = matrix[j][idx[j]];
			}
		}
		array[i++] = matrix[min_idx][idx[min_idx]++];
	}
	free(idx);
	return array;
}

void print_result(char **array, int dim) {
	char name[21];
	printf("Output file name: ");
	scanf("%s", name);
	FILE* fp = fopen(name, "w");
	if (fp == NULL) {
		printf("Error opening the output file.\n");
		exit(EXIT_FAILURE);
	}
	fprintf(fp, "%d\n", dim);
	for (int i = 0; i < dim; i++) {
		fprintf(fp, "%s\n", array[i]);
	}
	fclose(fp);
}

void free_memory(char ***matrix, char **array, int R, int C) {
	for (int i = 0; i < R; i++) {
		for (int j = 0; j < C; j++)
			free(matrix[i][j]);
		free(matrix[i]);
	}
	free(matrix);
	free(array);
}

int main(void) {
	int R, C;
	char*** matrix = read_file(&R, &C);
	char** array = merge_matrix(matrix, R, C);
	print_result(array, R * C);
	free_memory(matrix, array, R, C);
	return EXIT_SUCCESS;
}