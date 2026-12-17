// 3872. Longest Arithmetic Sequence After Changing At Most One Element
#include "leetcode.h"

int longestArithmetic(int *nums, int numsSize) {
  int n = numsSize, ans = 0;
  int (*left)[2] = malloc(n * sizeof(int[2]));
  left[0][0] = 1;
  left[0][1] = 0;
  for (int i = 1; i < n; i++) {
    int d = nums[i] - nums[i - 1];
    if (i > 1 && left[i - 1][1] == d) {
      left[i][0] = left[i - 1][0] + 1;
      left[i][1] = d;
    } else {
      left[i][0] = 2;
      left[i][1] = d;
    }
    ans = fmax(ans, left[i][0]);
  }
  if (ans == n) {
    free(left);
    return n;
  }
  ans++;
  int (*right)[2] = malloc(n * sizeof(int[2]));
  for (int i = n - 2; i >= 0; i--) {
    int d = nums[i + 1] - nums[i];
    if (i < n - 2 && right[i + 1][1] == d) {
      right[i][0] = right[i + 1][0] + 1;
      right[i][1] = d;
    } else {
      right[i][0] = 2;
      right[i][1] = d;
    }
  }
  for (int i = 1; i < n - 1; i++) {
    int d = nums[i + 1] - nums[i - 1];
    if (d % 2)
      continue;
    int diff = d / 2;
    if (left[i - 1][1] == diff)
      ans = fmax(ans, left[i - 1][0] + 2);
    if (right[i + 1][1] == diff)
      ans = fmax(ans, right[i + 1][0] + 2);
    if (left[i - 1][1] == diff && right[i + 1][1] == diff)
      ans = fmax(ans, left[i - 1][0] + right[i + 1][0] + 1);
  }
  free(left);
  free(right);
  return ans;
}

int main() {
  int n1[] = {9, 7, 5, 10, 1};
  int n2[] = {1, 2, 6, 7};
  int r1 = longestArithmetic(n1, ARRAY_SIZE(n1));
  int r2 = longestArithmetic(n2, ARRAY_SIZE(n2));
  printf("%d\n", r1);
  assert(r1 == 5);
  printf("%d\n", r2);
  assert(r2 == 3);
}
