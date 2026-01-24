# mst_project最小生成树（MST）算法说明

## 一、实验目标
- 随机生成带权无向连通图，支持自定义顶点数。
- 分别用 Kruskal 和 Prim 两种算法求最小生成树（MST）。
- 对比两种算法在稀疏图和稠密图下的运行时间和结果。
- 支持导出 .dot 文件，便于用 Graphviz 工具可视化原图和MST。

## 二、工程结构
```
include/    // 头文件
src/        // 源文件
build/      // 编译输出
Makefile    // 编译脚本
README.md   // 实验说明
```

## 文件说明与主要函数

### include/graph.h
- 作用：图结构体与基本操作声明。
- 主要内容：
   - `typedef struct Graph`：图的结构体，包含顶点数、边数、边集、邻接矩阵。
   - `void generate_random_graph(Graph *g, int n, int m, int min_w, int max_w)`：生成随机连通图。
   - `void print_graph(const Graph *g)`：打印图的边信息。

### include/mst.h
- 作用：最小生成树算法声明。
- 主要内容：
   - `int kruskal_mst(const Graph *g, Edge *mst_edges)`：Kruskal 算法求 MST。
   - `int prim_mst(const Graph *g, Edge *mst_edges)`：Prim 算法求 MST。

### src/graph.c
- 作用：图的生成与打印实现。
- 主要函数：
   - `generate_random_graph`
   - `print_graph`

### src/mst.c
- 作用：最小生成树算法实现。
- 主要函数：
   - `kruskal_mst`
   - `prim_mst`

### src/main.c
- 作用：主程序入口，流程控制，测试与可视化导出。
- 主要函数：
   - `main`：主流程，包括输入、生成图、测试算法、导出 dot 文件。
   - `test_mst_algorithms`：测试两种 MST 算法并计时。
   - `export_graph_dot`：导出 dot 文件用于可视化。
   - `print_mst`：打印 MST 边集。

## 三、主要功能与实现
1. **图的生成**
   - 用户输入顶点数（10~30）。
   - 自动生成两种情况：
     - 最小边数（连通图，n-1条边）
     - 最大边数（完全图，n(n-1)/2条边）
2. **MST算法实现**
   - Kruskal算法
   - Prim算法
   - 输出最小生成树的权值和、边集、运行总耗时
3. **可视化导出**
   - 自动生成 .dot 文件（Graphviz格式），MST边高亮显示

## 四、程序运行
1. 运行：
   在终端运行mst.exe
2. 按提示输入顶点数，程序自动完成所有实验流程。

## 五、可视化方法
1. **在线可视化**（推荐）
   - 打开 https://dreampuf.github.io/GraphvizOnline/
   - 用记事本打开 .dot 文件，复制内容粘贴到网页左侧，即可看到图形。
   - MST的边会用红色高亮显示。


## 六、实验结论与拓展
- Kruskal适合稀疏图，Prim适合稠密图，实验结果与理论一致。
- 支持可视化，便于直观理解MST结构。
- 可进一步拓展：
  - 实现Boruvka算法、堆优化Prim等
  - 支持更大规模图、批量测试、结果导出等
  - 可视化美化、支持节点重命名等
菘蕊萱就要走起了 菘蕊萱就是最棒的

