/* 
 *
 * NAMING CONVENTIONS:
 * 
 * snake_case for variable and function names
 * PascalCase for defined types
 * ALLCAPS for macros 
 *
 * always use full name for function and variables unless:
 *   - its a common abbrevition(n,k,i)
 *   - it will be widely used and its easy to deduce its meaning
 *
 *
 * FUNCTION NAMING:
 *      return_type [data_structure]_[operation](parameters...)
 */

#include <stdbool.h>
#include <stdlib.h>

#define MAX(a,b) (((a) > (b)) ? (a) : (b))
#define MIN(a,b) (((a) < (b)) ? (a) : (b))

#define MAX_NODES 100

typedef struct {
  size_t node_1;
  size_t node_2;
  size_t weight;
} Edge;

typedef Edge ListType;

typedef struct {
  size_t length;
  ListType* values;
} List;

typedef struct {
  size_t n; // number of nodes
  size_t m; // number of edges
  List nodes[MAX_NODES];
} Graph;

typedef void (*NodeOperation)(size_t);

/*
 * List Operations
 */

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

/*
 * Basic Graph Operations
 */

Graph graph_new() {
  Graph g = {.n = 0, .m = 0};
  for (int i=0; i<MAX_NODES; i++)
    g.nodes[i] = list_new(MAX_NODES);

  return g;
};

static inline bool graph_node_exists(Graph *g, size_t node) {
  return g->nodes[node].length != 0;
}

bool * graph_make_visited_array(Graph *g) {
  bool * visited = (bool *) malloc(sizeof(bool) * MAX_NODES);
  return visited;
}

void graph_add_edge(Graph *g, size_t node_1, size_t node_2, size_t weight) {
  if (!graph_node_exists(g, node_1)) g->n++;
  if (!graph_node_exists(g, node_2)) g->n++;

  list_push(&g->nodes[node_1], (Edge){node_1, node_2, weight});
  list_push(&g->nodes[node_2], (Edge){node_1, node_2, weight});

  g->m++;
}

static inline size_t graph_degress(Graph *g, size_t node) {
  return g->nodes[node].length;
}
static inline Edge graph_neighbor(Graph *g, size_t node, size_t i) {
  return list_at(&g->nodes[node], i);
}

Edge * graph_edge_list(Graph *g) {
  Edge * edges = (Edge*) malloc(sizeof(Edge)*2*g->m);
  size_t edges_length = 0;

  for (int i=0; i < MAX_NODES; i++)
    if (graph_node_exists(g, i))
      for (int j=0; j < g->nodes[i].length; j++)
          edges[edges_length++] = graph_neighbor(g, i, j);

  return edges;
}

/* 
 * Graph Traversal Operations
 */

void graph_depth_first_search_step(Graph *g, size_t node, bool * visited, NodeOperation node_operation) {
  if (visited[node]) return;
  visited[node] = true;
  node_operation(node);

  for (int i=0; i < graph_degress(g, node); i++) {
    size_t ith_node = graph_neighbor(g, node, i).node_2;
    graph_depth_first_search_step(g, ith_node, visited, node_operation);
  }
}

void graph_depth_first_search(Graph *g, size_t node, NodeOperation node_operation) {
  bool * visited = graph_make_visited_array(g);
  graph_depth_first_search_step(g, node, visited, node_operation);
}


/*
 * Graph Shortest Path
 */


/*
 * Graph Spanning Tres
 */

int graph_edge_comparator(const void * first, const void * second) {
  Edge edge_1 = *(const Edge *) first;
  Edge edge_2 = *(const Edge *) second;

  if (edge_1.weight > edge_2.weight) return 1;
  if (edge_1.weight < edge_2.weight) return -1;
  return 0;
}

size_t union_find_representative(size_t * link, size_t node) {
  while (node != link[node]) node = link[node];
  return node;
}

bool union_find_same(size_t * link, size_t node_a, size_t node_b) {
  size_t a = union_find_representative(link, node_a);
  size_t b = union_find_representative(link, node_b);
  return a == b;
}

void union_find_unite(size_t * link, size_t * size, size_t node_a, size_t node_b) {
  size_t a = union_find_representative(link, node_a);
  size_t b = union_find_representative(link, node_b);

  if (size[a] < size[b]) {
    // swap a, b
    a = a ^ b;
    b = b ^ a;
    a = b ^ a;
  }

  size[a] += size[b];
  link[b] = a;
  
}

Graph graph_kruskal(Graph *g) {

  Edge * edges = graph_edge_list(g);
  size_t edges_length = 2*g->m;
  qsort(edges, edges_length, sizeof(Edge), graph_edge_comparator);

  
  Graph minimum_spanning_tree = graph_new();
  size_t * link = malloc(sizeof(size_t)*MAX_NODES);
  size_t * size = malloc(sizeof(size_t)*MAX_NODES);

  for (size_t i=1; i<=MAX_NODES; i++) {
    link[i] = i;
    size[i] = 1;
  }

  for (int i=0; i < edges_length; i++) {
    Edge e = edges[i];

    if (!union_find_same(link, e.node_1, e.node_2)) {
      union_find_unite(link, size, e.node_1, e.node_2);
      graph_add_edge(&minimum_spanning_tree, e.node_1, e.node_2, e.weight);
    }
  }

  return minimum_spanning_tree;
}
/*
 * Graph Cycle Detectoin
 */
