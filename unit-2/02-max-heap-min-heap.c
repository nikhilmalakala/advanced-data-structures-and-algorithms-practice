/*
 * Aim: Implement Max Heap and Min Heap operations.
 * Heap is a complete binary tree stored in an array: parent of i is (i-1)/2,
 * children of i are 2i+1 and 2i+2. Max heap: parent >= children.
 * Min heap: parent <= children.
 * Time complexity: insert/extract O(log n), peek O(1), build-heap O(n).
 */
#include <stdio.h>

#define MAX_SIZE 100

struct Heap {
    int a[MAX_SIZE];
    int size;
    int isMax; /* 1 = max heap, 0 = min heap */
};

void swapInt(int *x, int *y) { int t = *x; *x = *y; *y = t; }

/* Returns 1 if x should be above y in this heap. */
int higherPriority(struct Heap *h, int x, int y) {
    return h->isMax ? x > y : x < y;
}

void heapifyUp(struct Heap *h, int i) {
    while (i > 0 && higherPriority(h, h->a[i], h->a[(i - 1) / 2])) {
        swapInt(&h->a[i], &h->a[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

void heapifyDown(struct Heap *h, int i) {
    while (1) {
        int best = i, l = 2 * i + 1, r = 2 * i + 2;
        if (l < h->size && higherPriority(h, h->a[l], h->a[best])) best = l;
        if (r < h->size && higherPriority(h, h->a[r], h->a[best])) best = r;
        if (best == i) break;
        swapInt(&h->a[i], &h->a[best]);
        i = best;
    }
}

void insertKey(struct Heap *h, int key) {
    h->a[h->size] = key;
    heapifyUp(h, h->size);
    h->size++;
}

/* Build heap from an existing array in O(n). */
void buildHeap(struct Heap *h, int arr[], int n) {
    int i;
    h->size = n;
    for (i = 0; i < n; i++) h->a[i] = arr[i];
    for (i = n / 2 - 1; i >= 0; i--) heapifyDown(h, i);
}

int peek(struct Heap *h) { return h->size ? h->a[0] : -1; }

/* Remove and return the root (maximum in max heap, minimum in min heap). */
int extractRoot(struct Heap *h) {
    int root;
    if (h->size == 0) return -1;
    root = h->a[0];
    h->a[0] = h->a[h->size - 1];
    h->size--;
    if (h->size > 0) heapifyDown(h, 0);
    return root;
}

void display(struct Heap *h) {
    int i;
    for (i = 0; i < h->size; i++) printf("%d ", h->a[i]);
    printf("\n");
}

int main(void) {
    int keys[] = {15, 10, 20, 17, 8, 25};
    int n = sizeof(keys) / sizeof(keys[0]);
    int i;
    struct Heap maxHeap = {{0}, 0, 1};
    struct Heap minHeap = {{0}, 0, 0};
    struct Heap built = {{0}, 0, 1};

    printf("MAX HEAP\nInserting:");
    for (i = 0; i < n; i++) { printf(" %d", keys[i]); insertKey(&maxHeap, keys[i]); }
    printf("\nHeap array : "); display(&maxHeap);
    printf("Peek (max) : %d\n", peek(&maxHeap));
    printf("Extract max: %d\n", extractRoot(&maxHeap));
    printf("Heap array : "); display(&maxHeap);

    printf("\nMIN HEAP\nInserting:");
    for (i = 0; i < n; i++) { printf(" %d", keys[i]); insertKey(&minHeap, keys[i]); }
    printf("\nHeap array : "); display(&minHeap);
    printf("Peek (min) : %d\n", peek(&minHeap));
    printf("Extract min: %d\n", extractRoot(&minHeap));
    printf("Heap array : "); display(&minHeap);

    printf("\nBUILD HEAP (heapify) from array:");
    for (i = 0; i < n; i++) printf(" %d", keys[i]);
    buildHeap(&built, keys, n);
    printf("\nMax heap   : "); display(&built);
    return 0;
}

/* Sample Output:
MAX HEAP
Inserting: 15 10 20 17 8 25
Heap array : 25 17 20 10 8 15
Peek (max) : 25
Extract max: 25
Heap array : 20 17 15 10 8

MIN HEAP
Inserting: 15 10 20 17 8 25
Heap array : 8 10 20 17 15 25
Peek (min) : 8
Extract min: 8
Heap array : 10 15 20 17 25

BUILD HEAP (heapify) from array: 15 10 20 17 8 25
Max heap   : 25 17 20 10 8 15
*/
