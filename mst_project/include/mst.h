#ifndef MST_H
#define MST_H
#include "graph.h"

int kruskal_mst(const Graph *g, Edge *mst_edges);
int prim_mst(const Graph *g, Edge *mst_edges);

#endif // MST_H
