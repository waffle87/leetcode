// 3983. Subsequence After One Replacement
#include "leetcode.h"

bool canMakeSubsequence(char *s, char *t) {
  int n = strlen(s), m = strlen(t);
  if (n > m)
    return false;
  int *suffix = (int *)malloc((n + 1) * sizeof(int));
  memset(suffix, -1, (n + 1) * sizeof(int));
  suffix[n] = m;
  int j = m - 1;
  for (int i = n - 1; i >= 1; i--) {
    while (j >= 0 && t[j] != s[i])
      j--;
    if (j < 0)
      break;
    suffix[i] = j;
    j--;
  }
  int pre = -1;
  bool ans = false;
  for (int i = 0; i < n; i++) {
    if (suffix[i + 1] - pre >= 2) {
      ans = true;
      break;
    }
    pre++;
    while (pre < m && t[pre] != s[i])
      pre++;
    if (pre >= m)
      break;
  }
  free(suffix);
  return ans;
}

int main() {
  char *s1 = "cat", *t1 = "chat";
  char *s2 = "plane", *t2 = "apple";
  bool r1 = canMakeSubsequence(s1, t1);
  bool r2 = canMakeSubsequence(s2, t2);
  printf("%d\n", r1);
  assert(r1 == true);
  printf("%d\n", r2);
  assert(r2 == false);
}
