// 1992. Find All Groups of Farmland
#include "leetcode.h"

/*
 * given a 0-indexed 'm * n' binary matrix 'land' where a 0 represents a hectare
 * of forested land and a 1 represents a hectare of farmland. to keep the land
 * organised, there are designated rectangular areas of hectares that consist
 * entirely of farmland. these rectangular areas are called groups. no two
 * groups are adjacent, meaning farmland in one group is not four directionally
 * adjacent to another farmland in another group. return a 2d array containing
 * the 4 length arrays described above for each group o farmland in 'land'.
 */

void dfs(int **land, int row, int col, int x, int y, int *r1, int *c1, int *r2,
         int *c2) {
  int dir[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
  if (x < 0 || x >= row || y < 0 || y >= col || !land[x][y])
    return;
  if (x <= *r1 && y <= *c1) {
    *r1 = x;
    *c1 = y;
  } else if (x >= *r2 && y >= *c2) {
    *r2 = x;
    *c2 = y;
  }
  land[x][y] = 0;
  for (int i = 0; i < 4; i++)
    dfs(land, row, col, x + dir[i][0], y + dir[i][1], r1, c1, r2, c2);
}

int **findFarmland(int **land, int landSize, int *landColSize, int *returnSize,
                   int **returnColumnSizes) {
  int **ans = (int **)malloc(sizeof(int *) * (landSize * landColSize[0]));
  int r1, c1, r2, c2;
  *returnSize = 0;
  *returnColumnSizes = (int *)malloc(sizeof(int) * (landSize * landColSize[0]));
  for (int i = 0; i < landSize; i++) {
    for (int j = 0; j < landColSize[i]; j++) {
      if (land[i][j]) {
        r1 = r2 = i;
        c1 = c2 = j;
        dfs(land, landSize, landColSize[i], i, j, &r1, &c1, &r2, &c2);
        ans[*returnSize] = (int *)malloc(sizeof(int) * 4);
        ans[*returnSize][0] = r1;
        ans[*returnSize][1] = c1;
        ans[*returnSize][2] = r2;
        ans[*returnSize][3] = c2;
        (*returnColumnSizes)[*returnSize] = 4;
        (*returnSize)++;
      }
    }
  }
  return ans;
}

int main() {
  int l1i[3][3] = {{1, 0, 0}, {0, 1, 1}, {0, 1, 1}};
  int r1[2][4] = {{0, 0, 0, 0}, {1, 1, 2, 2}};
  int l2i[2][2] = {{1, 1}, {1, 1}};
  int r2[1][4] = {{0, 0, 1, 1}};
  int l3i[1][1] = {{0}};
  int r3[1][0] = {{}};
  struct two_d_arr *l1 =
      two_d_arr_init(ARRAY_SIZE(l1i), ARRAY_SIZE(l1i[0]), l1i);
  struct two_d_arr *l2 =
      two_d_arr_init(ARRAY_SIZE(l2i), ARRAY_SIZE(l2i[0]), l2i);
  struct two_d_arr *l3 =
      two_d_arr_init(ARRAY_SIZE(l3i), ARRAY_SIZE(l3i[0]), l3i);
  int rs1, *rcs1,
      **ffl1 = findFarmland(l1->arr, l1->row_size, l1->col_size, &rs1, &rcs1);
  int rs2, *rcs2,
      **ffl2 = findFarmland(l2->arr, l2->row_size, l2->col_size, &rs2, &rcs2);
  int rs3, *rcs3,
      **ffl3 = findFarmland(l3->arr, l3->row_size, l3->col_size, &rs3, &rcs3);
  printf("[");
  for (int i = 0; i < rs1; i++) {
    printf("[");
    for (int j = 0; j < rcs1[i]; j++) {
      printf("%d ", ffl1[i][j]);
      assert(ffl1[i][j] == r1[i][j]);
    }
    printf("]");
  }
  printf("]\n[");
  for (int i = 0; i < rs2; i++) {
    printf("[");
    for (int j = 0; j < rcs2[i]; j++) {
      printf("%d ", ffl2[i][j]);
      assert(ffl2[i][j] == r2[i][j]);
    }
    printf("]");
  }
  printf("]\n[");
  for (int i = 0; i < rs3; i++) {
    printf("[");
    for (int j = 0; j < rcs3[i]; j++) {
      printf("%d ", ffl3[i][j]);
      assert(ffl3[i][j] == r3[i][j]);
    }
    printf("]");
  }
  printf("]\n");
  for (int i = 0; i < rs1; i++)
    free(ffl1[i]);
  free(ffl1);
  for (int i = 0; i < rs2; i++)
    free(ffl2[i]);
  free(ffl2);
  for (int i = 0; i < rs3; i++)
    free(ffl3[i]);
  free(ffl3);
  free(rcs1);
  free(rcs2);
  free(rcs3);
  two_d_arr_free(l1);
  two_d_arr_free(l2);
  two_d_arr_free(l3);
}
