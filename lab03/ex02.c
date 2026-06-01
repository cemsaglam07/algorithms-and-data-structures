/*
An input file contains data on a set of employees.
For each employee there is a row in the file, including:
* Last and first name (a single C string, maximum 50 characters,
  e.g., Smith_John).
* Personal identification (exactly 16 characters).
* Data of hiring (format dd.mm.yyy, e.g, 30.05.2005).
* Salary (integer value, in euro).
Fields are space-separated.
Employees do not appear in any specific order.

* Input file name (the format is the previously defined one).
* A single string, representing a last and first name pair (e.g.,
  Clinton_Bill).
* A string made of only + and - characters (e.g., +++---+-+).

The program has to:
* Read the file.
* Store its content in a LIFO-logic list, but with two pointers for
  each element one pointing ahead and one pointing behind the element
  itself as:

  pHead  --> ----- --> ----- --> ----- --> ----- -X
			 |###|     |###|     |###|     |###|
		  X- ----- <-- ----- <-- ----- <-- -----

* Find in the list the element storing the employee whose name is
  passed on the command line as a second parameter.
* Move along the list in the
  - right direction for each '+' character
  - left direction for each '-' character
  in the third string parameter.
  For each visited node of the list (including the first one) the
  program has to print out (on standard output) all data of the
  employee (with the same format this data appears in the original
  input file).
  If the end of the list is reached (at either side) the program has to
  print-out the same element repeatedly.

Example
-------

Let the command line parameters be the following

file.txt Giallo_Antonio ---+

and the input file be the following

Rossi_Alberto A1B1C1D1E1F1G1H1 03.12.1998 1845
Giallo_Antonio A2B2C2D2E2F2G2H2 13.11.2007 1140
Verdi_Federica A3B3C3D3E3F3G3H3 25.09.1989 2157
Bianchi_Elena A4B4C4D4E4F4G3H4 15.02.2004 1345

The file has to be stored in the LIFO structure as:
Bianchi  ->  Verdi  -> Giallo  -> Rossi
Then, the program has to:
- find Giallo_Antonio in the list and print its data
- move left on Verdi and print its data (first -)
- move left again and print Bianchi (second -)
- do not move and print Bianchi again (third -)
- move right and print Verdi (first +):

Giallo_Antonio A2B2C2D2E2F2G2H2 13.11.2007 1140
Verdi_Federica A3B3C3D3E3F3G3H3 25.09.1989 2157
Bianchi_Elena A4B4C4D4E4F4G3H4 15.02.2004 1345
Bianchi_Elena A4B4C4D4E4F4G3H4 15.02.2004 1345
Verdi_Federica A3B3C3D3E3F3G3H3 25.09.1989 2157
*/

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>


typedef struct employee_t {
	char* name;
	char id[17];
	char data[11];
	int salary;
	struct employee_t* left;
	struct employee_t* right;
} employee_t;

employee_t* readFile(employee_t *head, char* fin) {
	FILE* input = fopen(fin, "r");
	if (input == NULL) {
		printf("Error opening file!\n");
		exit(EXIT_FAILURE);
	}
	char riga[256], name[21];
	while (fgets(riga, 256, input) != NULL) {
		employee_t* tmp = (employee_t *)malloc(sizeof(employee_t));
		if (tmp == NULL) {
			printf("Allocation Error.\n");
			exit(EXIT_FAILURE);
		}
		sscanf(riga, "%s %s %s %d", name, tmp->id, tmp->data, &tmp->salary);
		tmp->name = strdup(name);
		tmp->right = head;
		tmp->left = NULL;
		if (head != NULL) {
			head->left = tmp;
		}
		head = tmp;
	}
	fclose(input);
	return head;
}

void write(employee_t *headPtr, char* name, char *command) {
	employee_t *tmpPtr;
	int i;

	for (tmpPtr = headPtr; tmpPtr != NULL; tmpPtr = tmpPtr->right) {
		if (strcmp(tmpPtr->name, name) == 0) break;
	}

	if (tmpPtr == NULL) {
		return;
	}

	fprintf(stdout, "%s %s %s %d\n", tmpPtr->name, tmpPtr->id, tmpPtr->data, tmpPtr->salary);

	for (i = 0; i < strlen(command); i++) {
		if (command[i] == '+') {
			if (tmpPtr->right != NULL) {
				tmpPtr = tmpPtr->right;
			}
		} else if (tmpPtr->left != NULL) {
			tmpPtr = tmpPtr->left;
		}
		fprintf(stdout, "%s %s %s %d\n", tmpPtr->name, tmpPtr->id, tmpPtr->data, tmpPtr->salary);
	}
}

int main(int argc, char *argv[]) {
	if (argc != 4) {
		printf("Use as %s <input_file> <surname_name> <plusminus>", argv[0]);
		exit(EXIT_FAILURE);
	}
	FILE *fp = fopen(argv[1], "r");
	if (fp == NULL) {
		printf("Error reading the file.\n");
		exit(EXIT_FAILURE);
	}
	
	employee_t* head = NULL;
	head = readFile(head, argv[1]);

	employee_t *tmp1, *tmp2;
	write(head, argv[2], argv[3]);

	tmp1 = head;
	while (tmp1 != NULL)
	{
		free(tmp1->name);
		tmp2 = tmp1->right;
		free(tmp1);
		tmp1 = tmp2;
	}

	return (EXIT_SUCCESS);
}
