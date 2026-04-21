#include <stdio.h>
#include "graph.h"

void print_node(size_t node) {
  printf("%llu, ", node);
}
int main() {

  Graph g = graph_new(6);
  graph_add_edge(&g, 1, 2, 1);
  graph_add_edge(&g, 1, 4, 1);
  graph_add_edge(&g, 2, 5, 1);
  graph_add_edge(&g, 2, 3, 1);
  graph_add_edge(&g, 3, 6, 1);
  graph_add_edge(&g, 5, 6, 1);

  
  
  graph_depth_first_search(&g, 1, &print_node);
}
