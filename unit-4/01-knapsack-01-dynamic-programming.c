/*
 * Aim: Implement 0/1 Knapsack problem using Dynamic Programming.
 * Each item is either taken fully (1) or not taken (0).
 * Recurrence: dp[i][w] = max(dp[i-1][w], value[i-1] + dp[i-1][w-weight[i-1]])
 * Time complexity: O(n * W). Space complexity: O(n * W).
 */
#include <stdio.h>

#define MAX_ITEMS 20
#define MAX_CAPACITY 100

int maxInt(int a, int b) { return a > b ? a : b; }

int main(void) {
    int weight[] = {2, 3, 4, 5};
    int value[]  = {3, 4, 5, 6};
    int n = sizeof(weight) / sizeof(weight[0]);
    int capacity = 5;
    int dp[MAX_ITEMS + 1][MAX_CAPACITY + 1];
    int i, w;

    printf("Items (weight, value):");
    for (i = 0; i < n; i++) printf(" (%d, %d)", weight[i], value[i]);
    printf("\nKnapsack capacity: %d\n", capacity);

    /* Build DP table */
    for (i = 0; i <= n; i++) {
        for (w = 0; w <= capacity; w++) {
            if (i == 0 || w == 0) {
                dp[i][w] = 0;
            } else if (weight[i - 1] <= w) {
                dp[i][w] = maxInt(dp[i - 1][w],
                                  value[i - 1] + dp[i - 1][w - weight[i - 1]]);
            } else {
                dp[i][w] = dp[i - 1][w];
            }
        }
    }

    printf("\nDP Table:\n");
    for (i = 0; i <= n; i++) {
        for (w = 0; w <= capacity; w++) printf("%3d", dp[i][w]);
        printf("\n");
    }

    printf("\nMaximum value: %d\n", dp[n][capacity]);

    /* Reconstruct selected items by tracing back through the table */
    printf("Selected items:");
    w = capacity;
    for (i = n; i > 0 && w > 0; i--) {
        if (dp[i][w] != dp[i - 1][w]) {
            printf(" item %d (weight %d, value %d)", i, weight[i - 1], value[i - 1]);
            w -= weight[i - 1];
        }
    }
    printf("\n");
    return 0;
}

/* Sample Output:
Items (weight, value): (2, 3) (3, 4) (4, 5) (5, 6)
Knapsack capacity: 5

DP Table:
  0  0  0  0  0  0
  0  0  3  3  3  3
  0  0  3  4  4  7
  0  0  3  4  5  7
  0  0  3  4  5  7

Maximum value: 7
Selected items: item 2 (weight 3, value 4) item 1 (weight 2, value 3)
*/
