#include "mst.h"
#include <stdio.h>
#include <stdlib.h>

static int parent[MAX_VERTICES];
static int find(int x) { return parent[x] == x ? x : (parent[x] = find(parent[x])); }
static void unite(int x, int y) { parent[find(x)] = find(y); }

int kruskal_mst(const Graph *g, Edge *mst_edges) {
    for (int i = 0; i < g->n; ++i) parent[i] = i;
    Edge sorted[MAX_EDGES];
    for (int i = 0; i < g->m; ++i) sorted[i] = g->edges[i];
    for (int i = 0; i < g->m; ++i)
        for (int j = i + 1; j < g->m; ++j)
            if (sorted[i].w > sorted[j].w) {
                Edge t = sorted[i]; sorted[i] = sorted[j]; sorted[j] = t;
            }
    int cnt = 0, sum = 0;
    for (int i = 0; i < g->m && cnt < g->n - 1; ++i) {
        int u = sorted[i].u, v = sorted[i].v, w = sorted[i].w;
        if (find(u) != find(v)) {
            unite(u, v);
            mst_edges[cnt++] = sorted[i];
            sum += w;
        }
    }
    return sum;
}

int prim_mst(const Graph *g, Edge *mst_edges) {
    int n = g->n;
    int selected[MAX_VERTICES] = {0};
    int min_edge[MAX_VERTICES];
    int from[MAX_VERTICES];
    for (int i = 0; i < n; ++i) min_edge[i] = 1e9, from[i] = -1;
    min_edge[0] = 0;
    int sum = 0, cnt = 0;
    for (int i = 0; i < n; ++i) {
        int v = -1;
        for (int j = 0; j < n; ++j)
            if (!selected[j] && (v == -1 || min_edge[j] < min_edge[v])) v = j;
        selected[v] = 1;
        if (from[v] != -1) {
            mst_edges[cnt++] = (Edge){from[v], v, g->adj[from[v]][v]};
            sum += g->adj[from[v]][v];
        }
        for (int to = 0; to < n; ++to)
            if (g->adj[v][to] && !selected[to] && g->adj[v][to] < min_edge[to]) {
                min_edge[to] = g->adj[v][to];
                from[to] = v;
            }
    }
    return sum;
}
