#include<stdio.h>
#include<stdlib.h>
#include<string.h>

int comparisons = 0;

void swap(int *a ,int *b){
    int temp = *a;
    *a = *b;
    *b = temp;
}
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);
    for (int j = low; j < high; j++) {
        comparisons++;
        if(arr[j] < pivot ){
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        
        int leftSize = pi - low;
        int rightSize = high - pi;
        int totalSize = high - low + 1;
        
        
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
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
    
    printf("MAIN MENU (QUICK SORT)\n");
    printf("1. Ascending Data\n");
    printf("2. Descending Data\n");
    printf("3. Random Data\n");
    printf("4. ERROR (EXIT)\n");
    
    printf("Enter option: ");
    scanf("%d", &choice);
    
    switch (choice) {
        case 1:
            strcpy(inputFile, "inAsce.dat");
            strcpy(outputFile, "outQuickAsce.dat");
            break;
        case 2:
            strcpy(inputFile, "inDesc.dat");
            strcpy(outputFile, "outQuickDesc.dat");
            break;
        case 3:
            strcpy(inputFile, "inRand.dat");
            strcpy(outputFile, "outQuickRand.dat");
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
    
    
    quickSort(arr, 0, n - 1);
    
    printf("After Sorting: ");
    printArray(arr, n);
    
    writeFile(outputFile, arr, n);
    
    printf("Number of Comparisons: %d\n", comparisons);

    
    return 0;
}
