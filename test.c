#include <stdio.h>
#include "graph.h"

void print_node(size_t node) {
  printf("%llu, ", node);
}
int main() {

  Graph g = graph_new();
  graph_add_edge(&g, 1, 2, 3);
  graph_add_edge(&g, 1, 5, 5);

  graph_add_edge(&g, 2, 3, 5);
  graph_add_edge(&g, 2, 5, 6);

  graph_add_edge(&g, 3, 4, 9);
  graph_add_edge(&g, 3, 6, 4);
  
  graph_add_edge(&g, 5, 6, 2);

  graph_add_edge(&g, 6, 4, 7);

  
  
  graph_depth_first_search(&g, 1, &print_node);
  printf("\n");
  graph_kruskal(&g);
}
