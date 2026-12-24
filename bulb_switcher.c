// 319. Bulb Switcher
#include "leetcode.h"

/*
 * there are 'n' light bulbs that are initially off. you first turn on all the
 * bulbs, then you turn off every second bulb. on the third round, you toggle
 * every third bulb (turning on if it is off or vice-versa). for the i'th round,
 * you toggle every 'i' bulb for the n'th round, you only toggle the last bulb.
 * return the number that on after 'n'
 */

int bulbSwitch(int n) {
  double x = (double)n;
  (*(uint64_t *)&x) >>= 1;
  (*(uint64_t *)&x) += 0x1FF8000000000000ULL;
  x = (x * x + n) / (2 * x);
  x = (x * x + n) / (2 * x);
  return (int)((x * x + n) / (2 * x));
}

int main() {
  int r1 = bulbSwitch(3);
  int r2 = bulbSwitch(0);
  int r3 = bulbSwitch(1);
  printf("%d\n", r1);
  assert(r1 == 1);
  printf("%d\n", r2);
  assert(r2 == 0);
  printf("%d\n", r3);
  assert(r3 == 1);
}
