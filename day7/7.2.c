#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int u, v, w;
} EDGE;

int find(int parent[], int x) {
    while (parent[x] != x) x = parent[x];
    return x;
}

void unite(int parent[], int x, int y) {
    parent[y] = x;
}

int cmp(const void *a, const void *b) {
    return ((EDGE *)a)->w - ((EDGE *)b)->w;
}

int main() {
    int n, m, i, u, v, w;
    scanf("%d %d", &n, &m);
    EDGE edges[m];
    for (i = 0; i < m; i++) {
        scanf("%d %d %d", &edges[i].u, &edges[i].v, &edges[i].w);
    }
    qsort(edges, m, sizeof(EDGE), cmp);
    int parent[n + 1];
    for (i = 1; i <= n; i++) parent[i] = i;
    int total = 0, count = 0;
    printf("Edge   Cost\n");
    for (i = 0; i < m && count < n - 1; i++) {
        u = find(parent, edges[i].u);
        v = find(parent, edges[i].v);
        if (u != v) {
            printf("%d--%d   %d\n", edges[i].u, edges[i].v, edges[i].w);
            total += edges[i].w;
            unite(parent, u, v);
            count++;
        }
    }
    printf("Total Weight of the Spanning Tree: %d\n", total);
    return 0;
}
