// 2301. Match Substring After Replacement
#include "leetcode.h"

static int id(char c) {
  if ('0' <= c && c <= '9')
    return c - '0';
  if ('A' <= c && c <= 'Z')
    return c - 'A' + 10;
  return c - 'a' + 36;
}

bool matchReplacement(char *s, char *sub, char **mappings, int mappingsSize,
                      int *mappingsColSize) {
  int n = strlen(s), m = strlen(sub);
  uint64_t allowed[62];
  for (int i = 0; i < 62; i++)
    allowed[i] = UINT64_C(1) << i;
  for (int i = 0; i < mappingsSize; i++) {
    const char *p = mappings[i];
    allowed[id(p[0])] |= UINT64_C(1) << id(p[1]);
  }
  for (int i = 0; i < n - m + 1; i++) {
    for (int j = 0; j < m; j++) {
      if (!(allowed[id(sub[j])] & (UINT64_C(1) << id(s[i + j]))))
        break;
      if (j == m - 1)
        return true;
    }
  }
  return false;
}

int main() {
  char *s1 = "fool3e7bar";
  char *sub1 = "leet";
  char m1[3][2] = {{'e', '3'}, {'t', '7'}, {'t', '8'}};
  int mcs1[] = {2, 2, 2};
  char *s2 = "fooleetbar";
  char *sub2 = "f00l";
  char m2[1][2] = {{'o', '0'}};
  int mcs2[] = {2};
  char *s3 = "Fool33tbaR";
  char *sub3 = "leetd";
  char m3[5][2] = {{'e', '3'}, {'t', '7'}, {'t', '8'}, {'d', 'b'}, {'p', 'b'}};
  int mcs3[] = {2, 2, 2, 2, 2};
  bool r1 = matchReplacement(s1, sub1, (char **)m1, ARRAY_SIZE(m1), mcs1);
  bool r2 = matchReplacement(s2, sub2, (char **)m2, ARRAY_SIZE(m2), mcs2);
  bool r3 = matchReplacement(s3, sub3, (char **)m3, ARRAY_SIZE(m3), mcs3);
  printf("%d\n", r1);
  assert(r1 == true);
  printf("%d\n", r2);
  assert(r2 == false);
  printf("%d\n", r3);
  assert(r3 == true);
}
