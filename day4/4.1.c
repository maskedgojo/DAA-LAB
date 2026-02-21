#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int comp = 0;

void merge(int arr[], int left, int mid, int right) {
    int i, j, k;
    int n1 = mid - left + 1;
    int n2 = right - mid;
    
    int L[n1], R[n2];
    
    for (i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];
    
    i = 0;
    j = 0;
    k = left;
    
    while (i < n1 && j < n2) {
        comp++;
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }
    
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }
    
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
}

void mergeSort(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        
        merge(arr, left, mid, right);
    }
}

int readFile(char* filename, int arr[]) {
    FILE* file = fopen(filename, "r");
    int count = 0;
    while (fscanf(file, "%d", &arr[count]) == 1) {
        count++;
    }
    
    fclose(file);
    return count;
}

void writeFile(char* filename, int arr[], int n) {
    FILE* file = fopen(filename, "w");
    
    for (int i = 0; i < n; i++) {
        fprintf(file, "%d ", arr[i]);
    }
    
    fclose(file);
}

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int choice;
    int arr[500];
    int n;
    char inputFile[20], outputFile[25];
    
    printf("MAIN MENU (MERGE SORT)\n");
    printf("1. Ascending Data\n");
    printf("2. Descending Data\n");
    printf("3. Random Data\n");
    printf("4. exit\n");
    
    printf("Enter option: ");
    scanf("%d", &choice);
    
    switch (choice) {
        case 1:
            strcpy(inputFile, "inAsce.dat");
            strcpy(outputFile, "outMergeAsce.dat");
            break;
        case 2:
            strcpy(inputFile, "inDesc.dat");
            strcpy(outputFile, "outMergeDesc.dat");
            break;
        case 3:
            strcpy(inputFile, "inRand.dat");
            strcpy(outputFile, "outMergeRand.dat");
            break;
        case 4:
            printf("Exiting...\n");
            return 0;
        default:
            printf("Invalid option\n");
            return 0;
    }
    
    n = readFile(inputFile, arr);
    
    printf("Before Sorting: ");
    printArray(arr, n);
    
    comp = 0;
    mergeSort(arr, 0, n - 1);

    
    printf("After Sorting: ");
    printArray(arr, n);
    
    writeFile(outputFile, arr, n);
    
    printf("Number of comparisons: %d\n", comp);
    
    return 0;
}
