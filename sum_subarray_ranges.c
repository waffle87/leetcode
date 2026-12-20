// 2104. Sum of Subarray Ranges
#include "leetcode.h"

/*
 * you are given an integer array 'nums'. the range of a subarray of 'nums' is
 * the difference between the largest and smallest elements in the subarray.
 * return the sum of all subarray ranges of 'nums'.
 */

long long subArrayRanges(int *nums, int numsSize) {
  long long ans = 0;
  for (int i = 0; i < numsSize; ++i) {
    int min = nums[i], max = nums[i];
    for (int j = i; j < numsSize; ++j) {
      max = fmax(max, nums[j]);
      min = fmin(min, nums[j]);
      ans += max - min;
    }
  }
  return ans;
}

int main() {
  int n1[] = {1, 2, 3};
  int n2[] = {1, 3, 3};
  int n3[] = {4, -2, -3, 4, 1};
  long long r1 = subArrayRanges(n1, ARRAY_SIZE(n1));
  long long r2 = subArrayRanges(n2, ARRAY_SIZE(n2));
  long long r3 = subArrayRanges(n3, ARRAY_SIZE(n3));
  printf("%lld\n", r1);
  assert(r1 == 4);
  printf("%lld\n", r2);
  assert(r2 == 4);
  printf("%lld\n", r3);
  assert(r3 == 59);
}
