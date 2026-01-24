#include "graph.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void generate_random_graph(Graph *g, int n, int m, int min_w, int max_w) {
    g->n = n;
    g->m = 0;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            g->adj[i][j] = 0;
    int parent[MAX_VERTICES];
    for (int i = 1; i < n; ++i) {
        int p = rand() % i;
        int w = min_w + rand() % (max_w - min_w + 1);
        g->edges[g->m++] = (Edge){p, i, w};
        g->adj[p][i] = g->adj[i][p] = w;
    }
    while (g->m < m) {
        int u = rand() % n, v = rand() % n;
        if (u == v || g->adj[u][v]) continue;
        int w = min_w + rand() % (max_w - min_w + 1);
        g->edges[g->m++] = (Edge){u, v, w};
        g->adj[u][v] = g->adj[v][u] = w;
    }
}

void print_graph(const Graph *g) {
    printf("顶点数: %d, 边数: %d\n", g->n, g->m);
    for (int i = 0; i < g->m; ++i) {
        printf("%d --(%d)--> %d\n", g->edges[i].u, g->edges[i].w, g->edges[i].v);
    }
}
