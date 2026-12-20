// 3545. Minimum Deletions for At Most K Distinct Characters
#include "leetcode.h"

/*
 * you are given a string 's' consisting of lowercase english letters and an
 * integer 'k'. your task is to delete some of the characters in the string so
 * that the number of distinct characters i nthe resulting string is at most
 * 'k'. return the minimum number of deletions required to achieve this.
 */

int cmp(const void *a, const void *b) {
  return (*(const int *)a - *(const int *)b);
}

int minDeletion(char *s, int k) {
  int cnt[26] = {0}, freq[26], n = 0, ans = 0;
  for (int i = 0; s[i] != '\0'; i++)
    cnt[s[i] - 'a']++;
  for (int i = 0; i < 26; i++)
    if (cnt[i])
      freq[n++] = cnt[i];
  qsort(freq, n, sizeof(int), cmp);
  for (int i = 0; i < n - k; i++)
    ans += freq[i];
  return ans;
}

int main() {
  char *s1 = "abc";
  char *s2 = "aabb";
  char *s3 = "yyyzz";
  int r1 = minDeletion(s1, 2);
  int r2 = minDeletion(s2, 2);
  int r3 = minDeletion(s3, 1);
  printf("%d\n", r1);
  assert(r1 == 1);
  printf("%d\n", r2);
  assert(r2 == 0);
  printf("%d\n", r3);
  assert(r3 == 2);
}
