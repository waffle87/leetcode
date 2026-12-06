// 2097. Valid Arrangement of Pairs
#include "leetcode.h"

/*
 *you are given a 0-indexed 2d integer array 'pairs' where 'pairs[i] =
 * [start_i, end_i]'. an arrangement of 'pairs' is valid for every index 'i'
 * where '1 <= i < pairs.length', we have 'end_i-1 == start_i'. return any valid
 * arrangement of 'pairs'. note, the inputs will be generated such that there
 * exists a valid arrangement of 'pairs'.
 */

struct map {
  int leaf;
  struct map *next[10];
};

struct list {
  int val;
  struct list *next;
};

struct list *insert(int val, struct list *next) {
  struct list *obj = (struct list *)malloc(sizeof(struct list));
  obj->val = val;
  obj->next = next;
  return obj;
}

int find(int copy, int val, int *pos, struct map *buck, int *values) {
  if (!val) {
    if (!buck->leaf) {
      buck->leaf = ++(*pos);
      values[*pos] = copy;
    }
    return buck->leaf;
  }
  int next = val % 10;
  if (!buck->next[next])
    buck->next[next] = (struct map *)calloc(1, sizeof(struct map));
  return find(copy, val / 10, pos, buck->next[next], values);
}

struct list *pop(struct list *head) {
  struct list *temp = head;
  head = head->next;
  free(temp);
  return head;
}

int **validArrangement(int **pairs, int pairsSize, int *pairsColSize,
                       int *returnSize, int **returnColumnSizes) {
  struct map *buck = (struct map *)calloc(1, sizeof(struct map));
  int *values = (int *)malloc((pairsSize + 2) * sizeof(int));
  int *indegree = (int *)calloc(pairsSize + 2, sizeof(int));
  int *outdegree = (int *)calloc(pairsSize + 2, sizeof(int));
  int *search = (int *)malloc((pairsSize + 1) * sizeof(int));
  struct list **adj =
      (struct list **)calloc(pairsSize + 2, sizeof(struct list *));
  int pos = 0, start = 1;
  for (int i = 0; i < pairsSize; i++) {
    int start = find(pairs[i][0], pairs[i][0], &pos, buck, values),
        end = find(pairs[i][1], pairs[i][1], &pos, buck, values);
    adj[start] = insert(end, adj[start]);
    outdegree[start]++;
    indegree[end]++;
  }
  *returnSize = pairsSize;
  *returnColumnSizes = pairsColSize;
  for (int i = 1; i <= pos; i++)
    if (outdegree[i] == indegree[i] + 1) {
      start = i;
      break;
    }
  struct list *stack = 0;
  stack = insert(start, stack);
  int count = 0;
  while (stack) {
    int node = stack->val;
    if (adj[node]) {
      int next = adj[node]->val;
      adj[node] = pop(adj[node]);
      stack = insert(next, stack);
    } else {
      search[count++] = node;
      stack = pop(stack);
    }
  }
  for (int i = count - 2; i >= 0; i--) {
    pairs[count - i - 2][0] = values[search[i + 1]];
    pairs[count - i - 2][1] = values[search[i]];
  }
  free(values);
  free(search);
  return pairs;
}

int main() {
  int p1i[4][2] = {{5, 1}, {4, 5}, {11, 9}, {9, 4}};
  int r1[4][2] = {{11, 9}, {9, 4}, {4, 5}, {5, 1}};
  int p2i[3][2] = {{1, 3}, {3, 2}, {2, 1}};
  int r2[3][2] = {{1, 3}, {3, 2}, {2, 1}};
  int p3i[3][2] = {{1, 2}, {1, 3}, {2, 1}};
  int r3[3][2] = {{1, 2}, {2, 1}, {1, 3}};
  struct two_d_arr *p1 =
      two_d_arr_init(ARRAY_SIZE(p1i), ARRAY_SIZE(p1i[0]), p1i);
  struct two_d_arr *p2 =
      two_d_arr_init(ARRAY_SIZE(p2i), ARRAY_SIZE(p2i[0]), p2i);
  struct two_d_arr *p3 =
      two_d_arr_init(ARRAY_SIZE(p3i), ARRAY_SIZE(p3i[0]), p3i);
  int rs1, *rcs1,
      **va1 =
          validArrangement(p1->arr, p1->row_size, p1->col_size, &rs1, &rcs1);
  int rs2, *rcs2,
      **va2 =
          validArrangement(p2->arr, p2->row_size, p2->col_size, &rs2, &rcs2);
  int rs3, *rcs3,
      **va3 =
          validArrangement(p3->arr, p3->row_size, p3->col_size, &rs3, &rcs3);
  for (int i = 0; i < rs1; i++) {
    for (int j = 0; j < rcs1[i]; j++) {
      printf("%d ", va1[i][j]);
      assert(va1[i][j] == r1[i][j]);
    }
    printf("\n");
  }
  printf("\n");
  for (int i = 0; i < rs2; i++) {
    for (int j = 0; j < rcs2[i]; j++) {
      printf("%d ", va2[i][j]);
      assert(va2[i][j] == r2[i][j]);
    }
    printf("\n");
  }
  printf("\n");
  for (int i = 0; i < rs3; i++) {
    for (int j = 0; j < rcs3[i]; j++) {
      printf("%d ", va3[i][j]);
      assert(va3[i][j] == r3[i][j]);
    }
    printf("\n");
  }
  printf("\n");
  two_d_arr_free(p1);
  two_d_arr_free(p2);
  two_d_arr_free(p3);
}
