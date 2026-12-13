// 1844. Replace All Digits with Characters
#include "leetcode.h"

char *replaceDigits(char *s) {
  int n = strlen(s);
  for (int i = 1; i < n; i += 2)
    s[i] = s[i - 1] + (s[i] - '0');
  return s;
}

int main() {
  char *s1 = "a1c1e1", *r1 = "abcdef";
  char *s2 = "a1b2c3d4e", *r2 = "abbdcfdhe";
  char *rd1 = replaceDigits(s1);
  char *rd2 = replaceDigits(s2);
  printf("%s\n", rd1);
  assert(!strcpy(rd1, r1));
  printf("%s\n", rd2);
  assert(!strcpy(rd2, r2));
}
