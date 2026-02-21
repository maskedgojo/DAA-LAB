#include<stdio.h>
int main(){
        int n[100];
        FILE *fp=fopen("input.txt","r");
        if(fp==NULL){
                printf("Invalid file name.\n");
                return 1;
        }       
        // fscanf(fp,"%d",&n);
        // printf("%d\n",n);

        for(int i=0;i<5;i++){
                fscanf(fp,"%d",&n[i]);
                printf("%d ",n[i]);
        }
        return 0;
}