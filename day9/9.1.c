#include <stdio.h>
#include <limits.h>

#define MAX 10

int m[MAX][MAX], s[MAX][MAX], p[MAX];

void printOptimal(int i, int j) {
    if (i == j) printf("A%d", i);
    else {
        printf("(");
        printOptimal(i, s[i][j]);
        printf(" ");
        printOptimal(s[i][j] + 1, j);
        printf(")");
    }
}

int main() {
    int n, r, c;
    printf("Enter number of matrices: ");
    scanf("%d", &n);

    for (int i = 1; i <= n; i++) {
        printf("Enter row and col size of A%d: ", i);
        scanf("%d %d", &r, &c);
        if (i == 1) p[0] = r;
        else if (p[i - 1] != r) {
            printf("Incompatible dimensions!\n");
            return 0;
        }
        p[i] = c;
    }

    for (int i = 1; i <= n; i++) m[i][i] = 0;

    for (int L = 2; L <= n; L++)
        for (int i = 1; i <= n - L + 1; i++) {
            int j = i + L - 1;
            m[i][j] = INT_MAX;
            for (int k = i; k < j; k++) {
                int q = m[i][k] + m[k + 1][j] + p[i - 1] * p[k] * p[j];
                if (q < m[i][j]) {
                    m[i][j] = q;
                    s[i][j] = k;
                }
            }
        }

    printf("\nM Table:\n");
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++)
            printf("%-7d", (i <= j) ? m[i][j] : 0);
        printf("\n");
    }

    printf("\nS Table:\n");
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++)
            printf("%-7d", (i <= j) ? s[i][j] : 0);
        printf("\n");
    }

    printf("\nOptimal parenthesization: ");
    printOptimal(1, n);
    printf("\nThe optimal ordering of the given matrices requires %d scalar multiplications.\n", m[1][n]);

    return 0;
}
