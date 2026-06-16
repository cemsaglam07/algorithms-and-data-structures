/*
Write the function
void mul (int *v1, int *v2, int n, int **pv);
which multiplies the decimal number stored in the array v1 by the decimal number stored in v2. Numbers are stored
in the arrays one digit for each element. The value of n is the number of digits of the two numbers (and it can be
an extremely large value, allowing v1 and v2 to represent extremely large numbers). The function must apply the
standard sum-and-shift algorithm, taking care of the carry values, as indicated by the following example:

      0 3 2 x
      2 4 3 =
------------
0 0 0 0 9 6 +
0 0 1 2 8   =
0 0 6 4
-----------
0 0 7 7 7 6
Notice that, to avoid overflow, the final product has to be represented on 2 ·n digits. Function mult has to allocate
the array referenced by the pointer pv, and it has to return the result in this array.
Write the entire program using standard C libraries but implement all required personal libraries. Modularize the
program adequately, and report a brief description of the data structure and the logic adopted in plain English.
Unclear or awkward programs, complex or impossible to understand, will be penalized in terms of the final evaluation.
*/
