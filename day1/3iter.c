#include <stdio.h>
int main(){
    int n;
    printf("no. of terms: ");
    scanf("%d", &n);
    int f=0, s=1, next, i;
    printf("%d ", f);
    printf("%d ", s);
    for (i=0;i<n-2;i=i+3){
       for(int j = 0;j <3 && i+j <n-2 ;j++){
        next = f+s;
        printf("%d ", next);
        f = s;
        s = next;
       }
    }
    return 0;
}