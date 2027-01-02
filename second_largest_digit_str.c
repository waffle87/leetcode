// 1796. Second Largest Digit in a String
#include "leetcode.h"

/*
 * given an alphanumeric string 's' return the second largest numerical digit
 * that appears in 's', or otherwise return -1 if it does not exist. an
 * alphanumeric string is a string consisting of lowercase english letters and
 * digits.
 */

int secondHighest(char *s) {
  int first = -1, second = -1;
  for (int i = 0; s[i]; i++) {
    if (isdigit(s[i])) {
      int num = s[i] - '0';
      if (num > first) {
        second = first;
        first = num;
      } else if (num < first && num > second)
        second = num;
    }
  }
  return second;
}

int main() {
  char *s1 = "dfa12321afd";
  char *s2 = "abc1111";
  int r1 = secondHighest(s1);
  int r2 = secondHighest(s2);
  printf("%d\n", r1);
  assert(r1 == 2);
  printf("%d\n", r2);
  assert(r2 == -1);
}
