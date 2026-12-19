// 1961. Check If String Is a Prefix of Array
#include "leetcode.h"

/*
 * given a string 's' and an array of strings 'words', determine whether 's' is
 * a prefix string of 'words'. a string 's' is a prefix string of 'words' if 's'
 * can be made by concatenating the first 'k' strings in 'words' for some
 * positive 'k' no larger than 'words.length'. return true if 's' is a prefix
 * string of 'words' and false otherwise.
 */

bool isPrefixString(char *s, char **words, int wordsSize) {
  int i = 0, j = 0;
  while (s[i] != '\0') {
    if (j >= wordsSize || strncmp(&s[i], words[j], strlen(words[j])))
      return false;
    i += strlen(words[j]);
    j++;
  }
  return true;
}

int main() {
  char *s1 = "iloveleetcode";
  char *w1[] = {"i", "love", "leetcode", "apples"};
  char *s2 = "iloveleetcode";
  char *w2[] = {"apples", "i", "love", "leetcode"};
  bool r1 = isPrefixString(s1, w1, ARRAY_SIZE(w1));
  bool r2 = isPrefixString(s2, w2, ARRAY_SIZE(w2));
  printf("%d\n", r1);
  assert(r1 == true);
  printf("%d\n", r2);
  assert(r2 == false);
}
