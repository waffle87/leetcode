// 2295. Replace Elements in an Array
#include "leetcode.h"

struct hash_item {
  int key;
  int val;
  UT_hash_handle hh;
};

struct hash_item *hash_find_item(struct hash_item **obj, int key) {
  struct hash_item *p_entry = NULL;
  HASH_FIND_INT(*obj, &key, p_entry);
  return p_entry;
}

bool hash_add_item(struct hash_item **obj, int key, int val) {
  if (hash_find_item(obj, key))
    return false;
  struct hash_item *p_entry =
      (struct hash_item *)malloc(sizeof(struct hash_item));
  p_entry->key = key;
  p_entry->val = val;
  HASH_ADD_INT(*obj, key, p_entry);
  return true;
}

void hash_set_item(struct hash_item **obj, int key, int val) {
  struct hash_item *p_entry = hash_find_item(obj, key);
  if (!p_entry)
    hash_add_item(obj, key, val);
  else
    p_entry->val = val;
}

int hash_get_item(struct hash_item **obj, int key, int val) {
  struct hash_item *p_entry = hash_find_item(obj, key);
  if (!p_entry)
    return val;
  return p_entry->val;
}

void hash_free(struct hash_item **obj) {
  struct hash_item *curr = NULL, *tmp = NULL;
  HASH_ITER(hh, *obj, curr, tmp) {
    HASH_DEL(*obj, curr);
    free(curr);
  }
}

int *arrayChange(int *nums, int numsSize, int **operations, int operationsSize,
                 int *operationsColSize, int *returnSize) {
  struct hash_item *trans = NULL;
  for (int i = operationsSize - 1; i >= 0; --i) {
    int x = operations[i][0], y = operations[i][1];
    int val = hash_find_item(&trans, y) ? hash_get_item(&trans, y, y) : y;
    hash_set_item(&trans, x, val);
  }
  for (int i = 0; i < numsSize; i++)
    if (hash_find_item(&trans, nums[i]))
      nums[i] = hash_get_item(&trans, nums[i], nums[i]);
  hash_free(&trans);
  *returnSize = numsSize;
  return nums;
}

int main() {
  int n1[] = {1, 2, 4, 6};
  int o1i[3][2] = {{1, 3}, {4, 7}, {6, 1}};
  int r1[] = {3, 2, 7, 1}, rs1;
  int n2[] = {1, 2};
  int o2i[3][2] = {{1, 3}, {2, 1}, {3, 2}};
  int r2[] = {2, 1}, rs2;
  struct two_d_arr *o1 =
      two_d_arr_init(ARRAY_SIZE(o1i), ARRAY_SIZE(o1i[0]), o1i);
  struct two_d_arr *o2 =
      two_d_arr_init(ARRAY_SIZE(o2i), ARRAY_SIZE(o2i[0]), o2i);
  int *ac1 = arrayChange(n1, ARRAY_SIZE(n1), o1->arr, o1->row_size,
                         o1->col_size, &rs1);
  int *ac2 = arrayChange(n2, ARRAY_SIZE(n2), o2->arr, o2->row_size,
                         o2->col_size, &rs2);
  for (int i = 0; i < rs1; i++) {
    printf("%d ", ac1[i]);
    assert(ac1[i] == r1[i]);
  }
  printf("\n");
  for (int i = 0; i < rs2; i++) {
    printf("%d ", ac2[i]);
    assert(ac2[i] == r2[i]);
  }
  printf("\n");
  free(ac1);
  free(ac2);
  two_d_arr_free(o1);
  two_d_arr_free(o2);
}
