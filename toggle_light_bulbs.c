// 3842. Toggle Light Bulbs
#include "leetcode.h"

/*
 * you are given an array 'bulbs' of integers between 1 and 100. there are 100
 * light bulbs numbered from 1 to 100. all of them are switched off initially.
 * for each element 'bulb[i]' in the array 'bulbs', if the 'bulb[i]' light bulb
 * is currently switched off, switch it on. otherwise, switch it off. return the
 * list of integers denoting the light bulbs that are on in the end, sorted in
 * ascending order.
 */

int *toggleLightBulbs(int *bulbs, int bulbsSize, int *returnSize) {
  unsigned long long low = 0, high = 0;
  for (int i = 0; i < bulbsSize; i++) {
    int b = bulbs[i];
    if (b <= 64)
      low ^= 1ULL << (b - 1);
    else
      high ^= 1ULL << (b - 65);
  }
  int *ans = (int *)malloc(100 * sizeof(int));
  *returnSize = 0;
  for (int i = 0; i < 64; i++)
    if (low >> i & 1)
      ans[(*returnSize)++] = i + 1;
  for (int i = 0; i < 36; i++)
    if (high >> i & 1)
      ans[(*returnSize)++] = i + 65;
  return ans;
}

int main() {
  int b1[] = {10, 30, 20, 10}, r1[] = {20, 30};
  int b2[] = {100, 100}, r2[] = {};
  int rs1, *tlb1 = toggleLightBulbs(b1, ARRAY_SIZE(b1), &rs1);
  int rs2, *tlb2 = toggleLightBulbs(b2, ARRAY_SIZE(b2), &rs2);
  for (int i = 0; i < rs1; i++) {
    printf("%d ", tlb1[i]);
    assert(tlb1[i] == r1[i]);
  }
  printf("\n");
  for (int i = 0; i < rs2; i++) {
    printf("%d ", tlb2[i]);
    assert(tlb2[i] == r2[i]);
  }
  printf("\n");
  free(tlb1);
  free(tlb2);
}
