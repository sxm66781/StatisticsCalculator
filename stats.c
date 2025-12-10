#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int compare(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

double calculate_mean(int *arr, int size) {
    if (size == 0) return 0.0;
    long long sum = 0;
    for (int i = 0; i < size; i++)
        sum += arr[i];
    return (double)sum / size;
}

double calculate_median(int *arr, int size) {
    if (size == 0) return 0.0;
    int *sorted = (int*)malloc(size * sizeof(int));
    memcpy(sorted, arr, size * sizeof(int));
    qsort(sorted, size, sizeof(int), compare);

    double median;
    if (size % 2 == 0)
        median = (sorted[size/2 - 1] + sorted[size/2]) / 2.0;
    else
        median = sorted[size/2];

    free(sorted);
    return median;
}

int* calculate_mode(int *arr, int size, int *mode_count, int *mode_frequency) {
    if (size == 0) {
        *mode_count = 0;
        *mode_frequency = 0;
        return NULL;
    }

    int *sorted = (int*)malloc(size * sizeof(int));
    memcpy(sorted, arr, size * sizeof(int));
    qsort(sorted, size, sizeof(int), compare);

    int max_freq = 1, count = 1;
    for (int i = 1; i < size; i++) {
        if (sorted[i] == sorted[i - 1]) {
            count++;
            if (count > max_freq)
                max_freq = count;
        } else count = 1;
    }

    *mode_count = 0;
    count = 1;
    for (int i = 1; i <= size; i++) {
        if (i < size && sorted[i] == sorted[i - 1]) count++;
        else {
            if (count == max_freq) (*mode_count)++;
            count = 1;
        }
    }

    int *modes = (int*)malloc((*mode_count) * sizeof(int));
    int idx = 0; 
    count = 1;

    for (int i = 1; i <= size; i++) {
        if (i < size && sorted[i] == sorted[i - 1]) count++;
        else {
            if (count == max_freq) modes[idx++] = sorted[i - 1];
            count = 1;
        }
    }

    *mode_frequency = max_freq;
    free(sorted);
    return modes;
}

void display_results(int *arr, int size) {
    printf("\n=== Statistics Calculator (C - Procedural) ===\n");
    printf("Dataset: ");
    for (int i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");

    printf("Mean: %.2f\n", calculate_mean(arr, size));
    printf("Median: %.2f\n", calculate_median(arr, size));

    int mode_count, mode_freq;
    int *modes = calculate_mode(arr, size, &mode_count, &mode_freq);

    printf("Mode(s) [frequency=%d]: ", mode_freq);
    for (int i = 0; i < mode_count; i++)
        printf("%d ", modes[i]);
    printf("\n");

    free(modes);
}

int main() {
    int data1[] = {1,2,3,4,5,5,6,7,8,9};
    int size1 = sizeof(data1) / sizeof(data1[0]);
    display_results(data1, size1);

    int data2[] = {10,20,20,30,30,40};
    int size2 = sizeof(data2) / sizeof(data2[0]);
    display_results(data2, size2);

    int data3[] = {5,5,5,10,15,20};
    int size3 = sizeof(data3) / sizeof(data3[0]);
    display_results(data3, size3);

    return 0;
}
