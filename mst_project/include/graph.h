#ifndef GRAPH_H
#define GRAPH_H

#define MAX_VERTICES 100
#define MAX_EDGES 10000

typedef struct {
    int u, v, w;
} Edge;

typedef struct {
    int n, m; // n: 顶点数, m: 边数
    Edge edges[MAX_EDGES];
    int adj[MAX_VERTICES][MAX_VERTICES]; // 权值，0表示无边
} Graph;

void generate_random_graph(Graph *g, int n, int m, int min_w, int max_w);
void print_graph(const Graph *g);

#endif // GRAPH_H
