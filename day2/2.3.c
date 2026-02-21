// 1.3 Aim of the program: Write a program to read ‘n’ integers from a disc file that must contain some duplicate values and store them into an array. Perform the following operations on the array.
// a)Find out the total number of duplicate elements.
// b)Find out the most repeating element in the array.

// Input:
// Enter how many numbers you want to read from file: 15

// Output:
// The content of the array: 10 40 35 47 68 22 40 10 98 10 50 35 68 40 10
// Total number of duplicate values = 4
// The most repeating element in the array = 10

#include <stdio.h>
int main(){
    FILE *file;
    int arr[100], count[100] = {0};
    int n, i,j, count = 0, maxCount = 0, mostRepeating ,duplicates = 0;
    printf("Enter how many numbers read from file: ");
    scanf("%d", &n);
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file!\n");
        return 1;
    }
    printf("Reading elements \n");
    for(i =0;i<n;i++){
        fscanf(file, "%d", &arr[i]);
        printf("%d ", arr[i]);
    }
    fclose(file);
    printf("\n");
    for (i = 0; i < n; i++) {
        count[i] = 1;
        for (j = i + 1; j < n; j++) {
            if (arr[i] == arr[j]) {
                count[i]++;
                arr[j] = -1;
            }
        }
    }
    for (i = 0; i < n; i++) {
        if (arr[i] != -1) {
            if (count[i] > 1) {
                duplicates++;
            }
            if (count[i] > maxCount) {
                maxCount = count[i];
                mostRepeating = arr[i];
            }
        }
    }

    printf ("Total number of duplicate elements are: %d \n",duplicates);
    printf("The most repeating element in the array is: %d \n",mostRepeating);
    return 0;

}