#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
struct person {
    int id;
	char name[MAX_NAME_LEN];
	int age;
	int height;
	int weight;
};

int readData(const char *filename, struct person **arr){
    FILE *fp = fopen(filename,"r");
    int n = 0;
    char line[200];
    while(fgets(line,sizeof(line),fp)) n++;
    rewind(fp);

    *arr = malloc(n * sizeof(struct person));
    for (int i = 0; i < n; i++) {
         if (fgets(line, sizeof(line), fp)) {
        sscanf(line, "%d %[A-Za-z ] %d %d %d",
               &(*arr)[i].id,
               (*arr)[i].name,
               &(*arr)[i].age,
               &(*arr)[i].height,
               &(*arr)[i].weight);
    }
    }
    fclose(fp);
    return n;
}
void displayALL(struct person *arr, int n) {
    printf("ID\tName\t\tAge\tHeight\tWeight\n");
    for(int i = 0; i < n; i++){
        printf("%d\t%s\t%d\t%d\t%d\n",arr[i].id, arr[i].name, arr[i].age, arr[i].height, arr[i].weight);
    }
}

void swap(struct person *a, struct person *b) {
    struct person temp = *a;
    *a = *b;
    *b = temp;
}

void makeMinHeapByAge(struct person *arr , int n) {
    for(int i =1;i<n;i++){
        int j = i;
        while(j>0 && arr[(j-1)/2].age > arr[j].age){
            swap (&arr[j], &arr[(j-1)/2]);
            j = (j-1)/2;
        }
    }
    printf("Min-heap created by age:\n");
    displayALL(arr, n);
}
void makeMaxHeapByWeight(struct person *arr , int n) {
    for(int i =1;i<n;i++){
        int j = i;
        while(j>0 && arr[(j-1)/2].weight < arr[j].weight){
            swap (&arr[j], &arr[(j-1)/2]);
            j = (j-1)/2;
        }
    }
    printf("Min-heap created by age:\n");
    displayALL(arr, n);
}

void insertMinHeap(struct person arr[], int n, struct person p) {
    arr[n] = p;
    int i = n;
    n = n + 1;
    while (i > 0 && arr[(i-1)/2].age > arr[i].age) {
        swap(&arr[i], &arr[(i-1)/2]);
        i = (i-1)/2;
    }
    printf("Inserted.\n");
    displayALL(arr, n);

}
void showYoungestWeight(struct person arr[], int n) {
    int youngestIndex = 0;
    for (int i = 1; i < n; i++) {
        if (arr[i].age < arr[youngestIndex].age) {
            youngestIndex = i;
        }
    }
    float kg = arr[youngestIndex].weight * 0.453592;
    printf("Youngest person: %s (age %d), Weight: %.2f kg\n",arr[youngestIndex].name, arr[youngestIndex].age, kg);
}
void deleteOldest(struct person arr[], int *n) {
    int oldestIndex = 0;
    for (int i = 1; i < *n; i++) {
        if (arr[i].age > arr[oldestIndex].age) {
            oldestIndex = i;
        }
    }
    printf("Deleting oldest person: %s (age %d)\n",arr[oldestIndex].name, arr[oldestIndex].age);
    arr[oldestIndex] = arr[*n - 1];
    *n = *n - 1;
}


int main() {
    struct person *arr = NULL;
    struct person p;
    int n = 0;
    int option;
    char filename[50];

    do {
        printf("\nMenu:\n");
        printf("1. Read Data\n");
        printf("2. Create Min-heap by age\n");
        printf("3. Create Max-heap by weight\n");
        printf("4. Display weight of the youngest person\n");
        printf("5. Insert a new person into the Min-heap\n");
        printf("6. Delete the oldest person\n");
        printf("7. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &option);

        switch (option) {
        case 1:
            printf("Enter filename to read data: ");
            scanf("%s", filename);
            n = readData(filename, &arr);
            if (n > 0) 
                displayALL(arr, n);
            break;

        case 2:
            if (arr && n) makeMinHeapByAge(arr, n);
            else printf("No data.\n");
            break;

        case 3:
            if (arr && n) makeMaxHeapByWeight(arr, n);
            else printf("No data.\n");
            break;

        case 4:
            if (arr && n) showYoungestWeight(arr, n);
            else printf("No data.\n");
            break;

        case 5:
            arr = realloc(arr, (n+1) * sizeof(struct person));
            printf("Enter Id Name Age Height Weight: ");
            scanf("%d %[^\n] %d %d %d", &p.id, p.name, &p.age, &p.height, &p.weight);
            insertMinHeap(arr, n, p);
            n++;
            break;

        case 6:
            if (arr && n) deleteOldest(arr, &n);
            else printf("No data.\n");
            break;

        case 7:
            printf("Exiting...\n");
            break;

        default:
            printf("Invalid option.\n");
            break;
        }

    } while (option != 7);

    free(arr);  
    return 0;
}

   