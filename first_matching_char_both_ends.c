// 3884. First Matching Character From Both Ends
#include "leetcode.h"

int firstMatchingIndex(char *s) {
  int n = strlen(s);
  for (int i = 0; i <= n / 2; ++i)
    if (s[i] == s[n - i - 1])
      return i;
  return -1;
}

int main() {
  char *s1 = "abcacbd";
  char *s2 = "abc";
  char *s3 = "abcdab";
  int r1 = firstMatchingIndex(s1);
  int r2 = firstMatchingIndex(s2);
  int r3 = firstMatchingIndex(s3);
  printf("%d\n", r1);
  assert(r1 == 1);
  printf("%d\n", r2);
  assert(r2 == 1);
  printf("%d\n", r3);
  assert(r3 == -1);
}
