/*
 * Aim: Implement Single Source Shortest Paths using Greedy approach (Dijkstra).
 * Algorithm: Repeatedly pick the unvisited vertex with smallest distance
 * (greedy choice), relax its outgoing edges, mark it visited.
 * Works for graphs with non-negative edge weights.
 * Time complexity: O(V^2) with adjacency matrix.
 */
#include <stdio.h>
#include <limits.h>

#define V 6
#define INF INT_MAX

/* Weighted adjacency matrix, 0 = no edge. Vertices 0..5 */
int graph[V][V] = {
    {0, 4, 0, 0, 0, 0},
    {4, 0, 8, 0, 0, 0},
    {0, 8, 0, 7, 0, 4},
    {0, 0, 7, 0, 9, 14},
    {0, 0, 0, 9, 0, 10},
    {0, 0, 4, 14, 10, 0}
};

void printPath(int parent[], int v) {
    if (parent[v] == -1) { printf("%d", v); return; }
    printPath(parent, parent[v]);
    printf(" -> %d", v);
}

void dijkstra(int src) {
    int dist[V], visited[V], parent[V];
    int i, count;

    for (i = 0; i < V; i++) {
        dist[i] = INF;
        visited[i] = 0;
        parent[i] = -1;
    }
    dist[src] = 0;

    for (count = 0; count < V - 1; count++) {
        /* Greedy choice: unvisited vertex with minimum distance */
        int u = -1, min = INF;
        for (i = 0; i < V; i++) {
            if (!visited[i] && dist[i] < min) { min = dist[i]; u = i; }
        }
        if (u == -1) break; /* remaining vertices unreachable */
        visited[u] = 1;

        /* Relax edges from u */
        for (i = 0; i < V; i++) {
            if (graph[u][i] && !visited[i] &&
                dist[u] + graph[u][i] < dist[i]) {
                dist[i] = dist[u] + graph[u][i];
                parent[i] = u;
            }
        }
    }

    printf("Shortest paths from source %d:\n", src);
    printf("Vertex   Distance   Path\n");
    for (i = 0; i < V; i++) {
        printf("%6d %10d   ", i, dist[i]);
        printPath(parent, i);
        printf("\n");
    }
}

int main(void) {
    dijkstra(0);
    return 0;
}

/* Sample Output:
Shortest paths from source 0:
Vertex   Distance   Path
     0          0   0
     1          4   0 -> 1
     2         12   0 -> 1 -> 2
     3         19   0 -> 1 -> 2 -> 3
     4         26   0 -> 1 -> 2 -> 5 -> 4
     5         16   0 -> 1 -> 2 -> 5
*/
