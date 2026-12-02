// 1202. Smallest String With Swaps
#include "leetcode.h"

int find(int *parent, int x) {
  if (parent[x] != x)
    parent[x] = find(parent, parent[x]);
  return parent[x];
}

void unite(int a, int b, int *parent) {
  parent[find(parent, a)] = find(parent, b);
}

int cmp_int(const void *a, const void *b) { return (*(int *)a) - (*(int *)b); }

int cmp_char(const void *a, const void *b) {
  return (*(char *)a) - (*(char *)b);
}

char *smallestStringWithSwaps(char *s, int **pairs, int pairsSize,
                              int *pairsColSize) {
  int n = strlen(s);
  int *parent = (int *)malloc(n * sizeof(int));
  int *root = (int *)malloc(n * sizeof(int));
  int *cnt = (int *)calloc(n, sizeof(int));
  for (int i = 0; i < n; i++)
    parent[i] = i;
  for (int i = 0; i < pairsSize; i++)
    unite(pairs[i][0], pairs[i][1], parent);
  for (int i = 0; i < n; i++) {
    root[i] = find(parent, i);
    cnt[root[i]]++;
  }
  char *ans = (char *)malloc((n + 1) * sizeof(char));
  strcpy(ans, s);
  for (int r = 0; r < n; r++) {
    if (!cnt[r])
      continue;
    int m = cnt[r], k = 0;
    int *idx = (int *)malloc(m * sizeof(int));
    char *c = (char *)malloc(m * sizeof(char));
    for (int i = 0; i < n; i++)
      if (root[i] == r) {
        idx[k] = i;
        c[k] = s[i];
        k++;
      }
    qsort(idx, m, sizeof(int), cmp_int);
    qsort(c, m, sizeof(char), cmp_char);
    for (int i = 0; i < m; i++)
      ans[idx[i]] = c[i];
    free(idx);
    free(c);
  }
  ans[n] = '\0';
  free(parent);
  free(root);
  free(cnt);
  return ans;
}

int main() {
  char *s1 = "dcab", *r1 = "bacd";
  char *s2 = "dcab", *r2 = "abcd";
  char *s3 = "cba", *r3 = "abc";
  int p1i[2][2] = {{0, 3}, {1, 2}};
  int p2i[3][2] = {{0, 3}, {1, 2}, {0, 2}};
  int p3i[2][2] = {{0, 1}, {1, 2}};
  struct two_d_arr *p1 =
      two_d_arr_init(ARRAY_SIZE(p1i), ARRAY_SIZE(p1i[0]), p1i);
  struct two_d_arr *p2 =
      two_d_arr_init(ARRAY_SIZE(p2i), ARRAY_SIZE(p2i[0]), p2i);
  struct two_d_arr *p3 =
      two_d_arr_init(ARRAY_SIZE(p3i), ARRAY_SIZE(p3i[0]), p3i);
  char *ssws1 =
      smallestStringWithSwaps(s1, p1->arr, p1->row_size, p1->col_size);
  char *ssws2 =
      smallestStringWithSwaps(s2, p2->arr, p2->row_size, p2->col_size);
  char *ssws3 =
      smallestStringWithSwaps(s3, p3->arr, p3->row_size, p3->col_size);
  printf("%s\n", ssws1);
  assert(!strcmp(ssws1, r1));
  printf("%s\n", ssws2);
  assert(!strcmp(ssws2, r2));
  printf("%s\n", ssws3);
  assert(!strcmp(ssws3, r3));
  free(ssws1);
  free(ssws2);
  free(ssws3);
  two_d_arr_free(p1);
  two_d_arr_free(p2);
  two_d_arr_free(p3);
}
