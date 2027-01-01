/*
 * Aim: Sort the given list of elements using Merge Sort (Divide and Conquer).
 * Algorithm: Divide array into two halves, recursively sort each half,
 * then merge the two sorted halves.
 * Time complexity: O(n log n) in all cases. Space complexity: O(n).
 */
#include <stdio.h>
#include <stdlib.h>

void merge(int a[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    int *L = (int *)malloc(n1 * sizeof(int));
    int *R = (int *)malloc(n2 * sizeof(int));
    int i, j, k;

    for (i = 0; i < n1; i++) L[i] = a[left + i];
    for (j = 0; j < n2; j++) R[j] = a[mid + 1 + j];

    i = 0; j = 0; k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) a[k++] = L[i++];   /* <= keeps sort stable */
        else a[k++] = R[j++];
    }
    while (i < n1) a[k++] = L[i++];
    while (j < n2) a[k++] = R[j++];

    free(L);
    free(R);
}

void mergeSort(int a[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;  /* divide */
        mergeSort(a, left, mid);              /* conquer left half */
        mergeSort(a, mid + 1, right);         /* conquer right half */
        merge(a, left, mid, right);           /* combine */
    }
}

void printArray(int a[], int n) {
    int i;
    for (i = 0; i < n; i++) printf("%d ", a[i]);
    printf("\n");
}

int main(void) {
    int a[] = {38, 27, 43, 3, 9, 82, 10};
    int n = sizeof(a) / sizeof(a[0]);

    printf("Given list : ");
    printArray(a, n);
    mergeSort(a, 0, n - 1);
    printf("Sorted list: ");
    printArray(a, n);
    return 0;
}

/* Sample Output:
Given list : 38 27 43 3 9 82 10
Sorted list: 3 9 10 27 38 43 82
*/
