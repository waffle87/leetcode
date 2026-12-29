// 3530. Maximum Profit from Valid Topological Order in DAG
#include "leetcode.h"

/*
 * you are given a directed acyclic graph with 'n' nodes labeled from 0 to 'n -
 * 1', represented by a 2d array 'edges' where 'edges[i] = [u_i, v_i]' indicates
 * a directed edge from node 'u_i' to 'v_i'. each node has an associated score
 * given in an array 'score' where 'score[i]' represents the score of node 'i'.
 * you must process the nodes in a valid topological order. each node is
 * assigned a 1-based position in the processing order. the profit is calculated
 * by summing up the product of each node's score and its position in the
 * ordering. return the maximum possible profit achievable with an optimal
 * toplogical order.
 */

int maxProfit(int n, int **edges, int edgesSize, int *edgesColSize, int *score,
              int scoreSize) {
  int *pre = (int *)calloc(n, sizeof(int)), total = 1 << n;
  int *dp = (int *)malloc(total * sizeof(int));
  memset(dp, -1, total * sizeof(int));
  dp[0] = 0;
  for (int i = 0; i < edgesSize; i++)
    pre[edges[i][1]] |= 1 << edges[i][0];
  for (int s = 0; s < total; s++) {
    if (dp[s] == -1)
      continue;
    int pos = __builtin_popcount((unsigned)s) + 1;
    for (int v = 0; v < n; v++) {
      if (((s >> v) & 1) == 1 || (s & pre[v]) != pre[v])
        continue;
      int t = s | (1 << v);
      int val = dp[s] + pos * score[v];
      dp[t] = fmax(dp[t], val);
    }
  }
  int ans = dp[total - 1];
  free(pre);
  free(dp);
  return ans;
}

int main() {
  int e1i[1][2] = {{0, 1}}, s1[] = {2, 3};
  int e2i[2][2] = {{0, 1}, {0, 2}}, s2[] = {1, 6, 3};
  struct two_d_arr *e1 =
      two_d_arr_init(ARRAY_SIZE(e1i), ARRAY_SIZE(e1i[0]), e1i);
  struct two_d_arr *e2 =
      two_d_arr_init(ARRAY_SIZE(e2i), ARRAY_SIZE(e2i[0]), e2i);
  int r1 =
      maxProfit(2, e1->arr, e1->row_size, e1->col_size, s1, ARRAY_SIZE(s1));
  int r2 =
      maxProfit(2, e2->arr, e2->row_size, e2->col_size, s2, ARRAY_SIZE(s2));
  printf("%d\n", r1);
  assert(r1 == 8);
  printf("%d\n", r2);
  assert(r2 == 13);
  two_d_arr_free(e1);
  two_d_arr_free(e2);
}
