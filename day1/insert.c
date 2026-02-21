#include <stdio.h>

int main() {
    int size, i, num, pos;
    printf("Enter size: ");
    scanf("%d", &size);
    int arr[size];
    printf("Enter values: ");
    for(i = 0; i < size; i++) {
        scanf("%d", &arr[i]);
    }
    printf("Enter element to insert: ");
    scanf("%d", &num);
    printf("Enter the position: ", size + 1);
    scanf("%d", &pos);
    if(pos < 1 || pos > size + 1) {
        printf("Invalid", size + 1);
    } 
    else {
        for(i = size;i>=pos;i--){
            arr[i] = arr[i-1];
        }
        arr[pos-1] = num;
        printf("inserted \n");
        for(i = 0; i < size+1; i++) {
            printf("%d ", arr[i]);
        }
        printf("\n");
    }

    return 0;
}
