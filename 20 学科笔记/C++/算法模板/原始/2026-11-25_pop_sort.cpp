#include <stdio.h>
#define N 5

void swap (int *x, int *y) {
    int temp = *x;
    *x = *y;
    *y = temp;
}

void PopSort(int *array, const int size) {
    if (size <= 1) {
        return;  
    }

    for (int i = 0; i + 1 < size; i++) {
        if (array[i] > array[i + 1]) {
            swap(&array[i], &array[i + 1]);
        }
    }
    PopSort(array, size - 1);
}

int main() {
    int arr[N];
    for(auto &x : arr) scanf("%d", &x);
    PopSort(arr, N);

    for(int i = 0;i < N; i++) {
        printf("%d ", arr[i]);
    }printf("\n");
     
}