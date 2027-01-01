/*
 * Aim: Implement All Pairs Shortest Path problem using Dynamic Programming
 *      (Floyd-Warshall algorithm).
 * Recurrence: dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j])
 * for every intermediate vertex k.
 * Time complexity: O(V^3). Space complexity: O(V^2).
 */
#include <stdio.h>

#define V 4
#define INF 99999

int dist[V][V];
int nextHop[V][V]; /* next vertex on shortest path i -> j, for reconstruction */

void printPath(int i, int j) {
    if (nextHop[i][j] == -1) { printf("no path"); return; }
    printf("%d", i);
    while (i != j) {
        i = nextHop[i][j];
        printf(" -> %d", i);
    }
}

void floydWarshall(void) {
    int i, j, k;
    for (k = 0; k < V; k++) {
        for (i = 0; i < V; i++) {
            for (j = 0; j < V; j++) {
                if (dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                    nextHop[i][j] = nextHop[i][k];
                }
            }
        }
    }
}

int main(void) {
    /* Initial distance matrix, INF = no direct edge */
    int graph[V][V] = {
        {0,   5,   INF, 10},
        {INF, 0,   3,   INF},
        {INF, INF, 0,   1},
        {INF, INF, INF, 0}
    };
    int i, j;

    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            dist[i][j] = graph[i][j];
            nextHop[i][j] = (graph[i][j] == INF) ? -1 : j;
            if (i == j) nextHop[i][j] = i;
        }
    }

    floydWarshall();

    printf("All pairs shortest distances:\n");
    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            if (dist[i][j] == INF) printf("%7s", "INF");
            else printf("%7d", dist[i][j]);
        }
        printf("\n");
    }

    printf("\nShortest paths:\n");
    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            if (i != j && dist[i][j] != INF) {
                printf("%d to %d (distance %d): ", i, j, dist[i][j]);
                printPath(i, j);
                printf("\n");
            }
        }
    }
    return 0;
}

/* Sample Output:
All pairs shortest distances:
      0      5      8      9
    INF      0      3      4
    INF    INF      0      1
    INF    INF    INF      0

Shortest paths:
0 to 1 (distance 5): 0 -> 1
0 to 2 (distance 8): 0 -> 1 -> 2
0 to 3 (distance 9): 0 -> 1 -> 2 -> 3
1 to 2 (distance 3): 1 -> 2
1 to 3 (distance 4): 1 -> 2 -> 3
2 to 3 (distance 1): 2 -> 3
*/
