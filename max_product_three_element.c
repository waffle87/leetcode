// 3732. Maximum Product of Three Elements After One Replacement
#include "leetcode.h"

long long maxProduct(int *nums, int numsSize) {
  long long a = 0, b = 0;
  for (int i = 0; i < numsSize; i++) {
    long long x = llabs((long long)nums[i]);
    if (x > a) {
      b = a;
      a = x;
    } else if (x > b) {
      b = x;
    }
  }
  return a * b * 100000LL;
}

int main() {
  int n1[] = {-5, 7, 0};
  int n2[] = {-4, -2, -1, -3};
  int n3[] = {0, 10, 0};
  long long r1 = maxProduct(n1, ARRAY_SIZE(n1));
  long long r2 = maxProduct(n2, ARRAY_SIZE(n2));
  long long r3 = maxProduct(n3, ARRAY_SIZE(n3));
  printf("%lld\n", r1);
  assert(r1 == 3500000);
  printf("%lld\n", r2);
  assert(r2 == 1200000);
  printf("%lld\n", r3);
  assert(r3 == 0);
}
