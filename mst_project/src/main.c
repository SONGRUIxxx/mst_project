#ifdef _WIN32
#include <windows.h>
#endif
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "graph.h"
#include "mst.h"

#define REPEAT 1000000

void print_mst(const Edge *mst_edges, int edge_count) {
    for (int i = 0; i < edge_count; ++i) {
        printf("%d --(%d)--> %d\n", mst_edges[i].u, mst_edges[i].w, mst_edges[i].v);
    }
}

void export_graph_dot(const Graph *g, const char *filename, const Edge *mst_edges, int mst_edge_count) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        printf("无法写入 %s\n", filename);
        return;
    }
    fprintf(fp, "graph G {\n");
    // 标记MST边
    int is_mst[MAX_VERTICES][MAX_VERTICES] = {0};
    for (int i = 0; i < mst_edge_count; ++i) {
        int u = mst_edges[i].u, v = mst_edges[i].v;
        is_mst[u][v] = is_mst[v][u] = 1;
    }
    for (int i = 0; i < g->m; ++i) {
        int u = g->edges[i].u, v = g->edges[i].v, w = g->edges[i].w;
        if (u < v) {
            if (is_mst[u][v])
                fprintf(fp, "  %d -- %d [label=%d, color=red, penwidth=2.0];\n", u, v, w);
            else
                fprintf(fp, "  %d -- %d [label=%d];\n", u, v, w);
        }
    }
    fprintf(fp, "}\n");
    fclose(fp);
    printf("已导出可视化文件：%s\n", filename);
}

void test_mst_algorithms(const Graph *g, int n, const char *prefix) {
    Edge mst_edges[MAX_VERTICES];
    int mst_weight;
    clock_t start, end;
    double total_time;

    // Kruskal
    printf("\n【Kruskal算法测试】\n");
    start = clock();
    for (int i = 0; i < REPEAT; ++i) {
        kruskal_mst(g, mst_edges);
    }
    end = clock();
    mst_weight = kruskal_mst(g, mst_edges);
    printf("最小生成树权值和 = %d\n最小生成树的边：\n", mst_weight);
    print_mst(mst_edges, n-1);
    total_time = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Kruskal算法重复%d次总耗时：%.6f 秒\n", REPEAT, total_time);
    char dotfile[128];
    snprintf(dotfile, sizeof(dotfile), "%s_kruskal.dot", prefix);
    export_graph_dot(g, dotfile, mst_edges, n-1);

    // Prim
    printf("\n【Prim算法测试】\n");
    start = clock();
    for (int i = 0; i < REPEAT; ++i) {
        prim_mst(g, mst_edges);
    }
    end = clock();
    mst_weight = prim_mst(g, mst_edges);
    printf("最小生成树权值和 = %d\n最小生成树的边：\n", mst_weight);
    print_mst(mst_edges, n-1);
    total_time = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Prim算法重复%d次总耗时：%.6f 秒\n", REPEAT, total_time);
    snprintf(dotfile, sizeof(dotfile), "%s_prim.dot", prefix);
    export_graph_dot(g, dotfile, mst_edges, n-1);
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001); // 设置Windows终端为UTF-8
#endif
    srand((unsigned)time(NULL));
    int n, min_edges, max_edges;
    printf("请输入顶点数（10~30）：");
    while (scanf("%d", &n) != 1 || n < 10 || n > 30) {
        printf("输入无效，请输入10~30之间的整数：");
        while(getchar()!='\n');
    }
    min_edges = n - 1;
    max_edges = n * (n - 1) / 2;

    printf("\n【测试1：最小边数（连通图）】\n");
    printf("自动生成%d个顶点、%d条边的连通图，测试两种算法...\n", n, min_edges);
    Graph g1;
    generate_random_graph(&g1, n, min_edges, 1, 100);
    print_graph(&g1);
    test_mst_algorithms(&g1, n, "graph_min");

    printf("\n【测试2：最大边数（完全图）】\n");
    printf("自动生成%d个顶点、%d条边的完全图，测试两种算法...\n", n, max_edges);
    Graph g2;
    generate_random_graph(&g2, n, max_edges, 1, 100);
    print_graph(&g2);
    test_mst_algorithms(&g2, n, "graph_max");

    return 0;
}
