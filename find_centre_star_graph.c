// 1791. Find Center of Star Graph
#include "leetcode.h"

/*
 * there is an undirected star graph consisting of 'n' nodes labeled from 1 to
 * 'n'. a star graph is a graph where there is one centre node and exactly 'n -
 * 1' edges that connect the centre node with every other node. you are given a
 * 2d integer array 'edges' where 'edges[i] = [ui, vi]' indicates that there is
 * an edge between the node 'ui' and 'vi'. return the centre of the star graph.
 */

int findCenter(int **edges, int edgesSize, int *edgesColSize) {
  return edges[0][0] == edges[1][0] || edges[0][0] == edges[1][1] ? edges[0][0]
                                                                  : edges[0][1];
}

int main() {
  int e1i[3][2] = {{1, 2}, {2, 3}, {4, 2}};
  int e2i[4][2] = {{1, 2}, {5, 1}, {1, 3}, {1, 4}};
  struct two_d_arr *e1 =
      two_d_arr_init(ARRAY_SIZE(e1i), ARRAY_SIZE(e1i[0]), e1i);
  struct two_d_arr *e2 =
      two_d_arr_init(ARRAY_SIZE(e2i), ARRAY_SIZE(e2i[0]), e2i);
  int r1 = findCenter(e1->arr, e1->row_size, e1->col_size);
  int r2 = findCenter(e2->arr, e2->row_size, e2->col_size);
  printf("%d\n", r1);
  assert(r1 == 2);
  printf("%d\n", r2);
  assert(r2 == 1);
  two_d_arr_free(e1);
  two_d_arr_free(e2);
}
