// 3738. Longest Non-Decreasing Subarray After Replacing at Most One Element
#include "leetcode.h"

int longestSubarray(int *nums, int numsSize) {
  int *left = (int *)malloc(numsSize * sizeof(int));
  int *right = (int *)malloc(numsSize * sizeof(int));
  left[0] = 1;
  for (int i = 1; i < numsSize; i++) {
    if (nums[i] >= nums[i - 1])
      nums[i] = left[i - 1] + 1;
    else
      left[i] = 1;
  }
  right[numsSize - 1] = 1;
  for (int i = numsSize - 2; i >= 0; i--) {
    if (nums[i] <= nums[i + 1])
      right[i] = right[i + 1] + 1;
    else
      right[i] = 1;
  }
  int max_len = 0;
  for (int i = 0; i < numsSize; i++)
    max_len = fmax(max_len, fmax(left[i], right[i]));
  for (int i = 1; i < numsSize - 1; i++) {
    int curr = 1;
    if (nums[i + 1] >= nums[i - 1])
      curr = left[i - 1] + right[i + 1] + 1;
    else
      curr = fmax(left[i - 1], right[i + 1]) + 1;
    max_len = fmax(max_len, curr);
  }
  if (numsSize > 1)
    max_len = fmax(max_len, fmax(left[numsSize - 2], right[1])) + 1;
  free(left);
  free(right);
  return fmax(max_len, numsSize);
}

int main() {
  int n1[] = {1, 2, 3, 1, 2};
  int n2[] = {2, 2, 2, 2, 2};
  int r1 = longestSubarray(n1, ARRAY_SIZE(n1));
  int r2 = longestSubarray(n2, ARRAY_SIZE(n2));
  printf("%d\n", r1);
  assert(r1 == 4);
  printf("%d\n", r2);
  assert(r2 == 5);
}
