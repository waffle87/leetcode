// 3500. Minimum Cost to Divide Array Into Subarrays
#include "leetcode.h"

/*
 * you are given two integer arrays 'nums' and 'cost' of the same size and an
 * integer 'k'. you can divide 'nums' into subarrays. the cost of the i'th
 * subarray consisting of elements 'nums[l..r]' is '(nums[0] + nums[1] + ...
 * nums[r] + k * i) * (cost[l] + cost[l + 1] + ... + cost[r])'. note that 'i'
 * represents the order of the sbuarray. return the minimum total cost possible
 * from any valid division.
 */

long long minimumCost(int *nums, int numsSize, int *cost, int costSize, int k) {
  int n = numsSize;
  long long *s = (long long *)calloc(n + 1, sizeof(long long));
  long long *c = (long long *)calloc(n + 1, sizeof(long long));
  long long *f = (long long *)calloc(n + 1, sizeof(long long));
  int *q = (int *)malloc((n + 1) * sizeof(int));
  for (int i = 0; i < n; ++i) {
    s[i + 1] = s[i] + nums[i];
    c[i + 1] = c[i] + cost[i];
  }
  int head = 0, tail = 0;
  q[tail++] = 0;
  for (int i = 1; i <= n; ++i) {
    long long slope = s[i] + k;
    while (tail - head >= 2) {
      int a = q[head], b = q[head + 1];
      if (f[b] - f[a] <= slope * (c[b] - c[a]))
        ++head;
      else
        break;
    }
    int j = q[head];
    f[i] = f[j] + s[i] * (c[i] - c[j]) + 1LL * k * (c[n] - c[j]);
    while (tail - head >= 2) {
      int a = q[tail - 2], b = q[tail - 1];
      if ((f[b] - f[a]) * (c[i] - c[b]) >= (f[i] - f[b]) * (c[b] - c[a]))
        --tail;
      else
        break;
    }
    q[tail++] = i;
  }
  long long ans = f[n];
  free(s);
  free(c);
  free(f);
  free(q);
  return ans;
}

int main() {
  int n1[] = {3, 1, 4};
  int c1[] = {4, 6, 6};
  int n2[] = {4, 8, 5, 1, 14, 2, 2, 12, 1};
  int c2[] = {7, 2, 8, 4, 2, 2, 1, 1, 2};
  long long r1 = minimumCost(n1, ARRAY_SIZE(n1), c1, ARRAY_SIZE(c1), 1);
  long long r2 = minimumCost(n2, ARRAY_SIZE(n2), c2, ARRAY_SIZE(c2), 7);
  printf("%lld\n", r1);
  assert(r1 == 110);
  printf("%lld\n", r2);
  assert(r2 == 985);
}
