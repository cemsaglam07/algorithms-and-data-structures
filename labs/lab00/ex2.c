/*
A file defines a set of rectangles with the following format:
* Each row of the file contains 1 string and 2 real numbers:
  - The string (of 4 characters) is the rectangle identifier,
  - The two numbers specify the x and y coordinates,
    respectively, of one of its vertices
* For each rectangle, there are two lines in the file specifying
  the coordinate of two opposite vertices (top-right and
  bottom-left or top-left and bottom-right).
  Notice that, in general, the two rows defining a rectangle are
  not consecutive, and that it is not known which vertex they
  specify.
In any case, suppose the maximum number of rectangles is 100.

Write a C program that receives three file names on the command line:
- The first file is an input file, and it contains all rectangles
  specifications as previously indicated
- The second file is an output file, and it must contain the
  name of the rectangles ordered by ascending area values.
- The third file is an output file, and it must contain the
  name of the rectangles ordered by ascending perimeter values.

Suggestion
----------

Use an array of structures where each element on the array stores
the name and the two extreme coordinates.

Example
-------

Let us suppose that the program receives the following three parameters:
fileIn.txt fileArea.txt filePerimeter.txt

Moreover, let us suppose that the content of fileIn.txt is the following:

rct2  1.5 3.5
xxyy  -0.5 3.0
xxyy  1.5 2.0
abcd  1.0 4.5
ktkr  -2.5 1.5
abcd  2.0 2.0
rct2  3.5 -2.0
trya  2.5 -1.0
ktkr  1.5 3.5
trya  4.0 4.0

As areas and perimeters of the rectangles are:
rct2   area=11.00   perimeter=15.00
xxyy   area= 2.00   perimeter= 6.00
abcd   area= 2.50   perimeter= 7.00
ktkr   area= 8.00   perimeter=12.00
trya   area= 7.50   perimeter=13.00
the program has to generate the following two files:

fileArea.txt:
rct2
ktkr
trya
abcd
xxyy

filePerimeter.txt:
rct2
trya
ktkr
abcd
xxyy

Observation
-----------

The number of rectangles is undefined.
Which are the options that we have to define the data structure storing them?
Notice that several more options are going to be introduced during the course.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* struct declaration */
typedef struct point_t {
	float x;
	float y;
} point_t;

typedef struct rectangle_t {
	char code[5];
	point_t p1;
	point_t p2;
	float area;
	float perimeter;
} rectangle_t;

void file_read(char* filename, rectangle_t recs[], int *num) {
	FILE *fin = fopen(filename, "r");
	if (fin == NULL) {
		perror("Input file not readable!\n");
		exit(EXIT_FAILURE);
	}
	float x, y, l1, l2;
	int i;
	*num = 0;
	while (fscanf(fin, "%s%f%f", filename, &x, &y) != EOF && *num < 50) {
		for (i = 0; i < *num; i++)
			if (strcmp(filename, recs[i].code) == 0)
				break;
		if (i == *num) {
			/* rectangle NOT found: first point */
			strcpy(recs[i].code, filename);
			recs[i].p1.x = x;
			recs[i].p1.y = y;
			*num = *num + 1;
		} else {
			/* rectangle found: second point */
			recs[i].p2.x = x;
			recs[i].p2.y = y;
			l1 = fabs(x - recs[i].p1.x);
      		l2 = fabs(y - recs[i].p1.y);
			recs[i].area = l1 * l2;
			recs[i].perimeter = 2 * (l1 + l2);
		}
	}
	fclose(fin);
	return;
}


void sort1(rectangle_t recs[], int num_rct) {
	for (int i = 1; i < num_rct; i++) {
		rectangle_t curr = recs[i];
		int j = i;
		while ((--j >= 0) && (curr.area > recs[j].area)) {
			recs[j + 1] = recs[j];
		}
		recs[j + 1] = curr;
	}
}

void sort2(rectangle_t recs[], int num_rct) {
	rectangle_t curr;
	for (int i = 1; i < num_rct; i++) {
		curr = recs[i];
		int j = i;
		while ((--j >= 0) && (curr.perimeter > recs[j].perimeter)) {
			recs[j + 1] = recs[j];
		}
		recs[j + 1] = curr;
	}
}

void save(char* filename, rectangle_t recs[], int num_rct) {
	FILE* fout = fopen(filename, "w");
	if (fout == NULL) {
		fprintf(stderr, "Input file not readable!\n");
		return;
	}
	for (int i = 0; i < num_rct; i++)
		fprintf(fout, "%s\n", recs[i].code);
	fclose(fout);
	return;
}

int main(int argc, char *argv[]) {
	if (argc != 4) {
		printf("Use as: %s <file_input> <area_output> <perimeter_output>", argv[0]);
        exit(EXIT_FAILURE);
	}
	rectangle_t recs[50];
	int n;
	file_read(argv[1], recs, &n);
	sort1(recs, n);
	save(argv[2], recs, n);
	sort2(recs, n);
	save(argv[3], recs, n);
	return EXIT_SUCCESS;
}
