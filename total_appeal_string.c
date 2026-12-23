// 2262. Total Appeal of A String
#include "leetcode.h"

/*
 * the appeal of a string is the number of distinct characters found in the
 * string. for example, the appeal of "aabca" is 3 because it has 3 distinct
 * characters 'a', 'b' and 'c'. given a string 's', return the total appeal of
 * along long its substrings. a substring is a contiguous sequence of characters
 * within a string.
 */

long long appealSum(char *s) {
  long long n = strlen(s), ans = 0;
  long long total = n * (n + 1) / 2;
  long long prev[26], bad[26];
  for (int i = 0; i < 26; i++) {
    prev[i] = -1;
    bad[i] = 0;
  }
  for (long long i = 0; i < n; i++) {
    int c = s[i] - 'a';
    long long gap = i - prev[c] - 1;
    bad[c] += gap * (gap + 1) / 2;
    prev[c] = i;
  }
  for (int i = 0; i < 26; i++) {
    long long gap = n - prev[i] - 1;
    bad[i] += gap * (gap + 1) / 2;
    ans += total - bad[i];
  }
  return ans;
}

int main() {
  char *s1 = "aabca";
  char *s2 = "code";
  long long r1 = appealSum(s1);
  long long r2 = appealSum(s2);
  printf("%lld\n", r1);
  assert(r1 == 29);
  printf("%lld\n", r2);
  assert(r2 == 20);
}
