#include <stdio.h>
#include <stdlib.h>
#define INF 999999

int main() {
    int n, s, i, j;
    scanf("%d", &n);
    scanf("%d", &s);

    int cost[n][n];
    FILE *f = fopen("inUnAdjMat.dat", "r");
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++) {
            fscanf(f, "%d", &cost[i][j]);
            if (cost[i][j] == 0 && i != j)
                cost[i][j] = INF;
        }
    fclose(f);

    int selected[n];
    int mst[n][n];
    for (i = 0; i < n; i++)
        selected[i] = 0;
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            mst[i][j] = 0;

    selected[s-1] = 1;
    int edges = 0, total = 0;

    while (edges < n-1) {
        int min = INF, x = -1, y = -1;
        for (i = 0; i < n; i++) {
            if (selected[i])
                for (j = 0; j < n; j++)
                    if (!selected[j] && cost[i][j] < min) {
                        min = cost[i][j];
                        x = i;
                        y = j;
                    }
        }
        if (x != -1 && y != -1) {
            mst[x][y] = min == INF ? 0 : min;
            mst[y][x] = min == INF ? 0 : min;
            total += min;
            selected[y] = 1;
            edges++;
        }
    }

    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++) {
            if (mst[i][j] == INF)
                printf("0\n");
            else
                printf("%d\n", mst[i][j]);
        }
    printf("Total Weight of the Spanning Tree: %d\n", total);
    return 0;
}
