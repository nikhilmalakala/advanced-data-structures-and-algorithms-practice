/*
 * Aim: Implement Travelling Salesperson Problem using Branch and Bound.
 * Find the shortest tour visiting every city once and returning to start.
 * Branch: extend partial tour city by city. Bound: lower bound =
 * cost so far + sum of cheapest outgoing edge of each unvisited city
 * (+ cheapest return to start). Prune branches whose bound >= best tour.
 * Time complexity: O(n!) worst case, pruned heavily by the bound.
 */
#include <stdio.h>
#include <limits.h>
#include <string.h>

#define N 4
#define INF INT_MAX

/* Distance matrix between cities 0..3 */
int dist[N][N] = {
    {0, 10, 15, 20},
    {10, 0, 35, 25},
    {15, 35, 0, 30},
    {20, 25, 30, 0}
};

int bestCost = INF;
int bestPath[N + 1];
int currentPath[N + 1];
int visited[N];

/* Cheapest outgoing edge from a city (excluding itself). */
int minOutgoing(int city) {
    int i, min = INF;
    for (i = 0; i < N; i++) {
        if (i != city && dist[city][i] < min) min = dist[city][i];
    }
    return min;
}

/* Lower bound for completing the tour from the current partial path. */
int lowerBound(int level, int costSoFar) {
    int bound = costSoFar;
    int i;
    for (i = 0; i < N; i++) {
        if (!visited[i]) bound += minOutgoing(i);
    }
    bound += minOutgoing(currentPath[level - 1]); /* must still leave current city */
    return bound;
}

void tsp(int level, int costSoFar) {
    int i;
    if (level == N) {
        int total = costSoFar + dist[currentPath[N - 1]][0]; /* return to start */
        if (total < bestCost) {
            bestCost = total;
            memcpy(bestPath, currentPath, sizeof(currentPath));
            bestPath[N] = 0;
        }
        return;
    }
    /* Bound: prune if even the optimistic estimate cannot beat best tour */
    if (lowerBound(level, costSoFar) >= bestCost) return;

    for (i = 0; i < N; i++) {
        if (!visited[i]) {
            visited[i] = 1;
            currentPath[level] = i;
            tsp(level + 1, costSoFar + dist[currentPath[level - 1]][i]);
            visited[i] = 0; /* backtrack */
        }
    }
}

int main(void) {
    int i, j;
    printf("Distance matrix:\n");
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) printf("%4d", dist[i][j]);
        printf("\n");
    }

    visited[0] = 1;
    currentPath[0] = 0;
    tsp(1, 0);

    printf("\nBest tour: ");
    for (i = 0; i <= N; i++) printf("%d%s", bestPath[i], i < N ? " -> " : "\n");
    printf("Minimum cost: %d\n", bestCost);
    return 0;
}

/* Sample Output:
Distance matrix:
   0  10  15  20
  10   0  35  25
  15  35   0  30
  20  25  30   0

Best tour: 0 -> 1 -> 3 -> 2 -> 0
Minimum cost: 80
*/
