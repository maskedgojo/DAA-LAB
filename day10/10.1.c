#include <stdio.h>
#define INF 99999
#define MAX 20

int n, dist[MAX][MAX], next[MAX][MAX];

void printPath(int u, int v) {
    if (next[u][v] == 0) { printf("No path"); return; }
    printf("%d", u);
    while (u != v) {
        u = next[u][v];
        printf("-->%d", u);
    }
    printf("\n");
}

int main() {
    FILE *fp = fopen("inDiAdjMat2.dat", "r");
    if (!fp) { printf("Error opening file!\n"); return 0; }

    printf("Number of Vertices: ");
    scanf("%d", &n);

    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++) {
            fscanf(fp, "%d", &dist[i][j]);
            if (i != j && dist[i][j] == 0) dist[i][j] = INF;
            next[i][j] = (dist[i][j] != INF) ? j : 0;
        }
    fclose(fp);

    for (int k = 1; k <= n; k++)
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++)
                if (dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                    next[i][j] = next[i][k];
                }

    printf("\nShortest-path weight matrix:\n");
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++)
            printf("%d\t", (dist[i][j] == INF) ? 0 : dist[i][j]);
        printf("\n");
    }

    int u, v;
    printf("Enter the source and destination vertex: ");
    scanf("%d %d", &u, &v);

    printf("Shortest Path from vertex %d to vertex %d: ", u, v);
    printPath(u, v);
    printf("Path weight: %d\n", dist[u][v]);

    return 0;
}
