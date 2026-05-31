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

void file_read( char *name, rectangle_t rct[], int *num) {
	FILE *fin = fopen(name, "r");
	if (fin == NULL) {
		perror("Input file not readable!\n");
		exit(EXIT_FAILURE);
	}
	float x, y, l1, l2;
	int i;
	*num = 0;
	while (fscanf(fin, "%s%f%f", name, &x, &y) != EOF && *num < 50) {
		for (i = 0; i < *num; i++)
			if (strcmp(name, rct[i].code) == 0)
				break;
		if (i == *num) {
			/* rectangle NOT found: first point */
			strcpy(rct[i].code, name);
			rct[i].p1.x = x;
			rct[i].p1.y = y;
			*num = *num + 1;
		} else {
			/* rectangle found: second point */
			rct[i].p2.x = x;
			rct[i].p2.y = y;
			l1 = fabs(x - rct[i].p1.x);
      		l2 = fabs(y - rct[i].p1.y);
			rct[i].area = l1 * l2;
			rct[i].perimeter = 2 * (l1 + l2);
		}
	}
	fclose(fin);
	return;
}


void sort1(rectangle_t rct[], int num_rct) {
	rectangle_t current;
	int i, j;
	for (i = 1; i < num_rct; i++) {
		current = rct[i];
		j = i;
		while ((--j >= 0) && (current.area > rct[j].area))
		{
			rct[j + 1] = rct[j];
		}
		rct[j + 1] = current;
	}
	return;
}

void sort2(rectangle_t rct[], int num_rct) {
	rectangle_t current;
	int i, j;
	for (int i = 1; i < num_rct; i++) {
		current = rct[i];
		j = i;
		while ((--j >= 0) && (current.perimeter > rct[j].perimeter)) {
			rct[j + 1] = rct[j];
		}
		rct[j + 1] = current;
	}

	return;
}

void save(char *name, rectangle_t rct[], int num_rct) {
	FILE* fout = fopen(name, "w");
	if (fout == NULL) {
		fprintf(stderr, "Input file not readable!\n");
		return;
	}
	for (int i = 0; i < num_rct; i++)
		fprintf(fout, "%s\n", rct[i].code);
	fclose(fout);
	return;
}

int main(int argc, char *argv[]) {
	if (argc != 4) {
		perror("Wrong number of parameter.\n");
		return EXIT_FAILURE;
	}
	rectangle_t rct[50];
	int rectangle_num;
	file_read(argv[1], rct, &rectangle_num);
	sort1(rct, rectangle_num);
	save(argv[2], rct, rectangle_num);
	sort2(rct, rectangle_num);
	save(argv[3], rct, rectangle_num);
	return EXIT_SUCCESS;
}
