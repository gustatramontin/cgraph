/* 
 *
 * CONVENTIONS:
 *
 * snake_case for and function names
 * PascalCase for defined types
 * ALLCAPS for macros 
 *
 * Naming:
 *  always use full name unless:
 *    - its a common abbrevition(n,k,i)
 *    - the paraneter is the structure where the funcition operates
 *
 *
 * FUNCTION NAMING:
 *      [data_structure]_[operation]
 */

#include <stdbool.h>
#include <stdlib.h>

#define MAX(a,b) (((a) > (b)) ? (a) : (b))
#define MIN(a,b) (((a) < (b)) ? (a) : (b))

#define MAX_NODES 100

typedef struct {
  size_t node;
  size_t weight;
} Edge;

typedef Edge ListType;

typedef struct {
  size_t length;
  ListType* values;
} List;

List list_new(size_t max_size) {
  List l;
  l.length = 0;
  l.values = (ListType*) malloc(sizeof(ListType)*max_size);

  return l;
}

static inline void list_push(List *l, ListType value) {
  l->values[l->length++] = value;
}

static inline ListType list_at(List *l, size_t index) {
  return l->values[index];
}


typedef struct {
  size_t n; // number of nodes
  List nodes[MAX_NODES];
} Graph;

typedef void (*NodeOperation)(size_t);

Graph graph_new(size_t n) {
  Graph g;
  g.n = n;
  for (int i=0; i<MAX_NODES; i++) {
    g.nodes[i] = list_new(MAX_NODES);
  }

  return g;
};

bool * graph_make_visited_array(Graph *g) {
  bool * visited = (bool *) malloc(sizeof(bool) * g->n);
  return visited;
}

void graph_add_node(Graph *g, size_t value) {
  g->n = MAX(g->n, value);
}

void graph_add_edge(Graph *g, size_t node_1, size_t node_2, size_t weight) {
  list_push(&g->nodes[node_1], (Edge){node_2, weight});
  list_push(&g->nodes[node_2], (Edge){node_1, weight});
}

static inline size_t graph_degress(Graph *g, size_t node) {
  return g->nodes[node].length;
}
static inline Edge graph_neighbor(Graph *g, size_t node, size_t i) {
  return list_at(&g->nodes[node], i);
}

void graph_depth_first_search_step(Graph *g, size_t node, bool * visited, NodeOperation node_operation) {
  if (visited[node]) return;
  visited[node] = true;
  node_operation(node);

  for (int i=0; i < graph_degress(g, node); i++) {
    size_t ith_node = graph_neighbor(g, node, i).node;
    graph_depth_first_search_step(g, ith_node, visited, node_operation);
  }
}

void graph_depth_first_search(Graph *g, size_t node, NodeOperation node_operation) {
  bool * visited = graph_make_visited_array(g);
  graph_depth_first_search_step(g, node, visited, node_operation);
}

