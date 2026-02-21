#include <stdio.h>
#include <stdlib.h>

int gcd(int a, int b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

int main(int argc, char *argv[]) {
    FILE *inFile, *outFile;
    int a, b;

    if (argc != 3) {
        return 1;
    }

   inFile  = fopen(argv[1], "r");
   outFile = fopen(argv[2],"w");
   if(inFile  == NULL || outFile== NULL){
       return 1;
   }
   while(fscanf(inFile,"%d %d",&a,&b)==2){
         int result = gcd(a, b);
         fprintf(outFile, "The GCD of %d and %d is %d\n", a, b, result);
   }
    fclose(inFile);
    fclose(outFile);
    printf("PROGRAM EXECUTED");
    return 0;
}
