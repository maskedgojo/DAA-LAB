#include <stdio.h>
typedef struct {
    int item_id ;
    float item_profit;
    float item_weight;
    float profit_weight_ratio;
} Item;

void swap ( Item *a, Item *b ) {
    Item temp = *a;
    *a = *b;
    *b = temp;
}

void heapify ( Item arr[], int n, int i ) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    if ( left < n && arr[left].profit_weight_ratio > arr[largest].profit_weight_ratio )
        largest = left;
    if ( right < n && arr[right].profit_weight_ratio > arr[largest].profit_weight_ratio )
        largest = right;
    if ( largest != i ) {
        swap ( &arr[i], &arr[largest] );
        heapify ( arr, n, largest );
    }
}
void heapSort(Item arr[], int n) {
    for(int i = n/2 - 1; i >= 0; i--) heapify(arr, n, i);
    for(int i = n-1; i >=0; i--) {
        swap(&arr[0], &arr[i]);
        heapify(arr, i, 0);
    }
}

int main() {
    int n;
    printf("Enter number of items: ");
    scanf("%d", &n);
    Item items[n];
    for(int i = 0;i<n;i++){
        printf("Enter item id,profit and weight of item %d: ",i+1);
        scanf("%d %f %f",&items[i].item_id,&items[i].item_profit,&items[i].item_weight);
        items[i].profit_weight_ratio = items[i].item_profit/items[i].item_weight;
    }
    float capacity;
    printf("Enter the capacity of knapsack: ");
    scanf("%f", &capacity);
    heapSort(items, n);
    for(int i=0;i<n/2;i++) swap(&items[i], &items[n-i-1]);
    float total_profit=0;
    float amount_taken[n];
    for(int i=0;i<n;i++) amount_taken[i]=0;
    float remaining = capacity;
    for(int i=0;i<n && remaining>0;i++) {
        if(items[i].item_weight <= remaining) {
            amount_taken[i] = 1.0;
            total_profit += items[i].item_profit;
            remaining -= items[i].item_weight;
        } else {
            amount_taken[i] = remaining / items[i].item_weight;
            total_profit += items[i].item_profit * amount_taken[i];
            remaining = 0;
        }
    }
    printf("Item No   profit     Weight     Amount to be taken\n");
    for(int i=0;i<n;i++) {
        printf("%d     %f   %f   %f\n",items[i].item_id, items[i].item_profit, items[i].item_weight, amount_taken[i]);
    }
    printf("Maximum profit: %f\n", total_profit);
    return 0;

}
