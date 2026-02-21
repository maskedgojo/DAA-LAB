#include<stdio.h>
int main() {
    int size, pos, i;
    printf("Enter size : ");
    scanf("%d", &size);
    int arr[size];

     printf("Enter values: ");
    for(i = 0; i < size; i++) {
        scanf("%d", &arr[i]);
    }
     printf("Enter the position: ");
     scanf("%d", &pos);
    
    if(pos < 1 || pos > size) {
        printf("Invalid");
    } 
    else {
        for (i = pos-1;i<size-1;i++){
            arr[i] = arr[i+1];
        }
        size --;

        printf("DELETED \n");
        for(i = 0; i < size; i++) {
            printf("%d ", arr[i]);
        }
    }
    return 0;
}