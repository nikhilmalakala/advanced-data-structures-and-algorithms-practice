/*
 * Aim: Implement N-Queens problem using Backtracking algorithm.
 * Place N queens on an N x N board so no two queens attack each other
 * (same row, column or diagonal). Try a column, recurse; on failure,
 * backtrack and try the next column.
 * Time complexity: O(N!) worst case, heavily pruned in practice.
 */
#include <stdio.h>
#include <stdlib.h>

#define MAX_N 20

int board[MAX_N]; /* board[row] = column of queen in that row */
int n;
int solutionCount = 0;

int isSafe(int row, int col) {
    int i;
    for (i = 0; i < row; i++) {
        if (board[i] == col) return 0;                    /* same column */
        if (abs(board[i] - col) == row - i) return 0;     /* same diagonal */
    }
    return 1;
}

void printBoard(void) {
    int i, j;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            printf("%s ", board[i] == j ? "Q" : ".");
        }
        printf("\n");
    }
    printf("\n");
}

void solve(int row) {
    int col;
    if (row == n) {
        solutionCount++;
        if (n <= 8) { /* print boards only for small n, just count for large n */
            printf("Solution %d:\n", solutionCount);
            printBoard();
        }
        return;
    }
    for (col = 0; col < n; col++) {
        if (isSafe(row, col)) {
            board[row] = col;   /* place queen */
            solve(row + 1);     /* recurse to next row */
            /* backtrack: loop tries next column */
        }
    }
}

int main(void) {
    n = 4; /* change to 8 for the classic 8-queens problem (92 solutions) */
    printf("%d-Queens problem solutions:\n\n", n);
    solve(0);
    printf("Total solutions for N = %d: %d\n", n, solutionCount);
    return 0;
}

/* Sample Output:
4-Queens problem solutions:

Solution 1:
. Q . .
. . . Q
Q . . .
. . Q .

Solution 2:
. . Q .
Q . . .
. . . Q
. Q . .

Total solutions for N = 4: 2
*/
