// 2.1 Aim of the program: Write a program to find out the second smallest and second largest element stored in an array of n integers. 
// Input: Size of the array is ‘n’ and read ‘n’ number of elements from a disc file.
// Output: Second smallest, Second largest

#include<stdio.h>
#include<limits.h>

int main(){
    FILE *file;
    int n,i;
    int arr[100];
    int first_max = INT_MIN,second_max = INT_MIN;
    int first_min = INT_MAX, second_min = INT_MAX;
    file  = fopen("input.txt", "r");
    if(file == NULL){
        printf("NOT FOUND\n");
        return 1;
    }
    printf("enter size: ");
    scanf("%d", &n);
    printf("Reading elements \n");
    for(i =0;i<n;i++){
        fscanf(file, "%d", &arr[i]);
        printf("%d ", arr[i]);
    }
    fclose(file);
    printf("\n");
    for(i =0;i<n;i++){
        if(arr[i] > first_max){
                second_max = first_max;
                first_max = arr[i];
            } 
            else if(arr[i] > second_max && arr[i] < first_max){
                second_max = arr[i];
            }
            
            if(arr[i] < first_min){
                second_min = first_min;
                first_min = arr[i];
            } 
            else if(arr[i] < second_min && arr[i] > first_min){
                second_min = arr[i];
            }
    }
    printf("SECOND SMALLEST: %d\n", second_min);
    printf("SECOND LARGEST: %d\n", second_max);
    return 0;
}