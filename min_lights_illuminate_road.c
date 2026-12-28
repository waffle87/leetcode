// 3964. Minimum Lights to Illuminate a Road
#include "leetcode.h"

/*
 * you are given an integer array 'lights' of length 'n' representing positions
 * 0 through 'n - 1' on a road. for each position 'i': if 'lights[i] = v' where
 * 'v > 0' there is a working bulb at position 'i' that illuminates every
 * position from 'max(0, i - v)' to 'min(n - 1, i + v)' inclusively. if
 * 'lights[i] = 0', there is no working bulb at position 'i'. a position is
 * visible if it is illuminated by at least one working bulb. you may install
 * additional bulbs at any position. each additional bulb installed at position
 * 'j' illuminates positions 'max(0, j - 1)' to 'min(n - 1, j + 1)' inclusively.
 * return the minimum number of additional bulbs required to make every position
 * on the road visible.
 */

int minLights(int *lights, int lightsSize) {
  int *diff = (int *)calloc(lightsSize + 1, sizeof(int));
  for (int i = 0; i < lightsSize; i++)
    if (lights[i] > 0) {
      int left = fmax(0, i - lights[i]);
      int right = fmin(lightsSize - 1, i + lights[i]);
      diff[left]++;
      diff[right + 1]--;
    }
  int ans = 0, lit = 0;
  for (int i = 0; i < lightsSize; i++) {
    lit += diff[i];
    if (!lit) {
      ans++;
      lit++;
      int right = fmin(lightsSize - 1, i + 2);
      diff[right + 1]--;
    }
  }
  free(diff);
  return ans;
}

int main() {
  int l1[] = {0, 0, 0, 0};
  int l2[] = {0, 0, 0, 2, 0};
  int r1 = minLights(l1, ARRAY_SIZE(l1));
  int r2 = minLights(l2, ARRAY_SIZE(l2));
  printf("%d\n", r1);
  assert(r1 == 2);
  printf("%d\n", r2);
  assert(r2 == 1);
}
