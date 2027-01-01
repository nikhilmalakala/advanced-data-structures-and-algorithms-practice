/*
 * Aim: Implement collision resolution techniques of Hash data structure.
 * Techniques: Separate Chaining, Linear Probing, Quadratic Probing, Double Hashing.
 * Hash function: h(k) = k % TABLE_SIZE. Second hash: h2(k) = 7 - (k % 7).
 * Time complexity: average O(1) insert/search, worst case O(n).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 10
#define EMPTY -1

/* ---------- 1. Separate Chaining: each slot is a linked list ---------- */
struct Node {
    int key;
    struct Node *next;
};
struct Node *chainTable[TABLE_SIZE];

void chainInsert(int key) {
    int idx = key % TABLE_SIZE;
    struct Node *node = (struct Node *)malloc(sizeof(struct Node));
    node->key = key;
    node->next = NULL;
    if (chainTable[idx] == NULL) {
        chainTable[idx] = node;
    } else {
        struct Node *temp = chainTable[idx];
        while (temp->next != NULL) temp = temp->next;
        temp->next = node;
    }
}

int chainSearch(int key) {
    struct Node *temp = chainTable[key % TABLE_SIZE];
    while (temp != NULL) {
        if (temp->key == key) return 1;
        temp = temp->next;
    }
    return 0;
}

void chainDisplay(void) {
    int i;
    for (i = 0; i < TABLE_SIZE; i++) {
        struct Node *temp = chainTable[i];
        printf("  [%d] -> ", i);
        while (temp != NULL) {
            printf("%d -> ", temp->key);
            temp = temp->next;
        }
        printf("NULL\n");
    }
}

/* ---------- Open addressing: linear / quadratic / double hashing ---------- */
/* technique: 0 = linear, 1 = quadratic, 2 = double hashing */
int probeIndex(int key, int i, int technique) {
    int h = key % TABLE_SIZE;
    if (technique == 0) return (h + i) % TABLE_SIZE;
    if (technique == 1) return (h + i * i) % TABLE_SIZE;
    return (h + i * (7 - (key % 7))) % TABLE_SIZE;
}

void oaInsert(int table[], int key, int technique) {
    int i;
    for (i = 0; i < TABLE_SIZE; i++) {
        int idx = probeIndex(key, i, technique);
        if (table[idx] == EMPTY) { table[idx] = key; return; }
    }
    printf("  Table full, cannot insert %d\n", key);
}

int oaSearch(int table[], int key, int technique) {
    int i;
    for (i = 0; i < TABLE_SIZE; i++) {
        int idx = probeIndex(key, i, technique);
        if (table[idx] == EMPTY) return 0;
        if (table[idx] == key) return 1;
    }
    return 0;
}

void oaDisplay(int table[]) {
    int i;
    printf("  Index: ");
    for (i = 0; i < TABLE_SIZE; i++) printf("%4d", i);
    printf("\n  Value: ");
    for (i = 0; i < TABLE_SIZE; i++) {
        if (table[i] == EMPTY) printf("%4s", "-");
        else printf("%4d", table[i]);
    }
    printf("\n");
}

int main(void) {
    int keys[] = {12, 22, 32, 5, 15, 25, 7, 17}; /* many collisions mod 10 */
    int n = sizeof(keys) / sizeof(keys[0]);
    int i, t;
    const char *names[] = {"Linear Probing", "Quadratic Probing", "Double Hashing"};

    printf("Inserting keys:");
    for (i = 0; i < n; i++) printf(" %d", keys[i]);
    printf("  (table size %d)\n", TABLE_SIZE);

    printf("\n1) Separate Chaining\n");
    for (i = 0; i < n; i++) chainInsert(keys[i]);
    chainDisplay();
    printf("  Search 15: %s\n", chainSearch(15) ? "Found" : "Not found");
    printf("  Search 99: %s\n", chainSearch(99) ? "Found" : "Not found");

    for (t = 0; t < 3; t++) {
        int table[TABLE_SIZE];
        for (i = 0; i < TABLE_SIZE; i++) table[i] = EMPTY;
        printf("\n%d) %s\n", t + 2, names[t]);
        for (i = 0; i < n; i++) oaInsert(table, keys[i], t);
        oaDisplay(table);
        printf("  Search 25: %s\n", oaSearch(table, 25, t) ? "Found" : "Not found");
        printf("  Search 99: %s\n", oaSearch(table, 99, t) ? "Found" : "Not found");
    }
    return 0;
}

/* Sample Output:
Inserting keys: 12 22 32 5 15 25 7 17  (table size 10)

1) Separate Chaining
  [0] -> NULL
  [1] -> NULL
  [2] -> 12 -> 22 -> 32 -> NULL
  [3] -> NULL
  [4] -> NULL
  [5] -> 5 -> 15 -> 25 -> NULL
  [6] -> NULL
  [7] -> 7 -> 17 -> NULL
  [8] -> NULL
  [9] -> NULL
  Search 15: Found
  Search 99: Not found

2) Linear Probing
  Index:    0   1   2   3   4   5   6   7   8   9
  Value:    -   -  12  22  32   5  15  25   7  17
  Search 25: Found
  Search 99: Not found

3) Quadratic Probing
  Index:    0   1   2   3   4   5   6   7   8   9
  Value:    -   -  12  22  25   5  32   7  17  15
  Search 25: Found
  Search 99: Not found

4) Double Hashing
  Index:    0   1   2   3   4   5   6   7   8   9
  Value:    -  15  12  17  25  32   -   5  22   7
  Search 25: Found
  Search 99: Not found
*/
