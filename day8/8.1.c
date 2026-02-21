#include <stdio.h>
#include <limits.h>
#include <stdbool.h>

#define MAX 100
#define INF INT_MAX
int g[MAX][MAX], d[MAX], p[MAX], n; 
bool v[MAX];

void read() {
    FILE *f = fopen("inDiAdjMat1.dat", "r");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            fscanf(f, "%d", &g[i][j]);
    fclose(f);
}

int minD() {
    int m = INF, idx = -1;
    for (int i = 0; i < n; i++)
        if (!v[i] && d[i] < m) m = d[i], idx = i;
    return idx;
}

void path(int j) {
    if (p[j] == -1) { printf("%d", j + 1); return; }
    path(p[j]); printf("->%d", j + 1);
}

void dijkstra(int s) {
    for (int i = 0; i < n; i++) d[i] = INF, v[i] = 0, p[i] = -1;
    d[s] = 0;
    for (int c = 0; c < n - 1; c++) {
        int u = minD(); if (u == -1) break; v[u] = 1;
        for (int w = 0; w < n; w++)
            if (!v[w] && g[u][w] && d[u] + g[u][w] < d[w])
                d[w] = d[u] + g[u][w], p[w] = u;
    }
}

void print(int s) {
    printf("Source\tDestination\tCost\tPath\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t\t", s + 1, i + 1);
        if (d[i] == INF) printf("INF\t");
        else printf("%d\t", d[i]);
        if (i == s) printf("-\n");
        else if (d[i] == INF) printf("No path\n");
        else { path(i); printf("\n"); }
    }
}

int main() {
    int s;
    printf("Enter the Number of Vertices: "); scanf("%d", &n);
    read();
    printf("Enter the Source Vertex: "); scanf("%d", &s); s--;
    dijkstra(s);
    printf("\nOutput:\n"); print(s);
}
