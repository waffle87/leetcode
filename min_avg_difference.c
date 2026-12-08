// 2256. Minimum Average Difference
#include "leetcode.h"

int minimumAverageDifference(int *nums, int numsSize) {
  int n = numsSize, ans = 0;
  long long min = LLONG_MAX;
  long long pre_sum = 0, post_sum = 0;
  for (int i = 0; i < n; i++)
    post_sum += nums[i];
  for (int i = 0; i < n; i++) {
    pre_sum += nums[i];
    post_sum -= nums[i];
    long long right_avg = (i == n - 1) ? 0 : post_sum / (n - 1 - i);
    long long avg_diff = llabs(pre_sum / (i + 1) - right_avg);
    if (avg_diff < min) {
      min = avg_diff;
      ans = i;
    }
  }
  return ans;
}

int main() {
  int n1[] = {2, 5, 3, 9, 5, 3};
  int n2[] = {0};
  int r1 = minimumAverageDifference(n1, ARRAY_SIZE(n1));
  int r2 = minimumAverageDifference(n2, ARRAY_SIZE(n2));
  printf("%d\n", r1);
  assert(r1 == 3);
  printf("%d\n", r2);
  assert(r2 == 0);
}
