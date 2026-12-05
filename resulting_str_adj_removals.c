// 3561. Resulting String After Adjacent Removals
#include "leetcode.h"

bool consecutive(char a, char b) { return abs(a - b) == 1 || abs(a - b) == 25; }

char *resultingString(char *s) {
  int n = strlen(s), m = -1;
  char *ans = (char *)malloc((n + 1) * sizeof(char));
  for (int i = 0; i < n; i++) {
    if (m >= 0 && consecutive(ans[m], s[i]))
      m--;
    else
      ans[++m] = s[i];
  }
  ans[m + 1] = '\0';
  return ans;
}

int main() {
  char *s1 = "abc", *r1 = "c";
  char *s2 = "adcb", *r2 = "";
  char *s3 = "zadb", *r3 = "db";
  char *rs1 = resultingString(s1);
  char *rs2 = resultingString(s2);
  char *rs3 = resultingString(s3);
  printf("%s\n", rs1);
  assert(!strcmp(rs1, r1));
  printf("%s\n", rs2);
  assert(!strcmp(rs2, r2));
  printf("%s\n", rs3);
  assert(!strcmp(rs3, r3));
  free(rs1);
  free(rs2);
  free(rs3);
}
