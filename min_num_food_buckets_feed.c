// 2086. Minimum Number of Food Buckets to Feed the Hamsters
#include "leetcode.h"

int minimumBuckets(char *hamsters) {
  int n = strlen(hamsters), ans = 0;
  for (int i = 0; i < n - 2; i++)
    if (hamsters[i] == 'H' && hamsters[i + 1] == 'H' && hamsters[i + 2] == 'H')
      return -1;
  for (int i = 0; i < n - 2;) {
    if (hamsters[i] == 'H' && hamsters[i + 1] == '.' &&
        hamsters[i + 2] == 'H') {
      i += 3;
      ans++;
    } else
      i++;
  }
  for (int i = 0; i < n; i++) {
    if (hamsters[i] == 'H') {
      if (!i) {
        if (i + 1 < n && hamsters[i + 1] == '.')
          ans++;
        else
          return -1;
      } else if (i == n - 1) {
        if (i - 1 >= 0 && hamsters[i - 1] == '.')
          ans++;
        else
          return -1;
      } else {
        if (hamsters[i - 1] == '.' || hamsters[i + 1] == '.')
          ans++;
        else
          return -1;
      }
    }
  }
  return ans;
}

int main() {
  char *h1 = "H..H";
  char *h2 = ".H.H.";
  char *h3 = ".HHH.";
  int r1 = minimumBuckets(h1);
  int r2 = minimumBuckets(h2);
  int r3 = minimumBuckets(h3);
  printf("%d\n", r1);
  assert(r1 == 2);
  printf("%d\n", r2);
  assert(r2 == 1);
  printf("%d\n", r3);
  assert(r3 == -1);
}
