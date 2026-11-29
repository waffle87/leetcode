// 2076. Process Restricted Friend Requests
#include "leetcode.h"

static int find(int *parent, int x) {
  while (x != parent[x]) {
    parent[x] = parent[parent[x]];
    x = parent[x];
  }
  return x;
}

bool *friendRequests(int n, int **restrictions, int restrictionsSize,
                     int *restrictionsColSize, int **requests, int requestsSize,
                     int *requestsColSize, int *returnSize) {
  int *parent = (int *)malloc(n * sizeof(int));
  int *size = (int *)malloc(n * sizeof(int));
  for (int i = 0; i < n; i++) {
    parent[i] = i;
    size[i] = 1;
  }
  bool *ans = (bool *)malloc(requestsSize * sizeof(bool));
  *returnSize = requestsSize;
  for (int i = 0; i < requestsSize; i++) {
    int pu = find(parent, requests[i][0]);
    int pv = find(parent, requests[i][1]);
    if (pu == pv) {
      ans[i] = true;
      continue;
    }
    bool ok = true;
    for (int j = 0; j < restrictionsSize; j++) {
      int px = find(parent, restrictions[j][0]);
      int py = find(parent, restrictions[j][1]);
      if ((px == pu && py == pv) || (px == pv && py == pu)) {
        ok = false;
        break;
      }
    }
    if (ok) {
      if (size[pu] < size[pv]) {
        int temp = pu;
        pu = pv;
        pv = temp;
      }
      parent[pv] = pu;
      size[pu] += size[pv];
    }
    ans[i] = ok;
  }
  free(parent);
  free(size);
  return ans;
}

int main() {
  int rs1, rs2, rs3;
  int res1i[1][2] = {{0, 1}};
  int req1i[2][2] = {{0, 2}, {2, 1}};
  int res2i[1][2] = {{0, 1}};
  int req2i[2][2] = {{1, 2}, {0, 2}};
  int res3i[3][2] = {{0, 1}, {1, 2}, {2, 3}};
  int req3i[4][2] = {{0, 4}, {1, 2}, {3, 1}, {3, 4}};
  struct two_d_arr *res1 =
      two_d_arr_init(ARRAY_SIZE(res1i), ARRAY_SIZE(res1i[0]), res1i);
  struct two_d_arr *req1 =
      two_d_arr_init(ARRAY_SIZE(req1i), ARRAY_SIZE(req1i[0]), req1i);
  struct two_d_arr *res2 =
      two_d_arr_init(ARRAY_SIZE(res2i), ARRAY_SIZE(res2i[0]), res2i);
  struct two_d_arr *req2 =
      two_d_arr_init(ARRAY_SIZE(req2i), ARRAY_SIZE(req2i[0]), req2i);
  struct two_d_arr *res3 =
      two_d_arr_init(ARRAY_SIZE(res3i), ARRAY_SIZE(res3i[0]), res3i);
  struct two_d_arr *req3 =
      two_d_arr_init(ARRAY_SIZE(req3i), ARRAY_SIZE(req3i[0]), req3i);
  bool r1[] = {true, false};
  bool r2[] = {true, false};
  bool r3[] = {true, false, true, false};
  bool *fr1 = friendRequests(3, res1->arr, res1->row_size, res1->col_size,
                             req1->arr, req1->row_size, req1->col_size, &rs1);
  bool *fr2 = friendRequests(3, res2->arr, res2->row_size, res2->col_size,
                             req2->arr, req2->row_size, req2->col_size, &rs2);
  bool *fr3 = friendRequests(5, res3->arr, res3->row_size, res3->col_size,
                             req3->arr, req3->row_size, req3->col_size, &rs3);
  for (int i = 0; i < rs1; i++) {
    printf("%d ", fr1[i]);
    assert(fr1[i] == r1[i]);
  }
  printf("\n");
  for (int i = 0; i < rs2; i++) {
    printf("%d ", fr2[i]);
    assert(fr2[i] == r2[i]);
  }
  printf("\n");
  for (int i = 0; i < rs3; i++) {
    printf("%d ", fr3[i]);
    assert(fr3[i] == r3[i]);
  }
  printf("\n");
  free(fr1);
  free(fr2);
  free(fr3);
  two_d_arr_free(res1);
  two_d_arr_free(req1);
  two_d_arr_free(res2);
  two_d_arr_free(req2);
  two_d_arr_free(res3);
  two_d_arr_free(req3);
}
