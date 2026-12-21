// 2060. Check if an Original String Exists Given Two Encoded Strings
#include "leetcode.h"

static bool vis[41][41][2001];

static bool dfs(char *s1, char *s2, int n, int m, int i, int j, int d) {
  if (i == n && j == m)
    return d == 0;
  if (vis[i][j][d + 1000])
    return false;
  vis[i][j][d + 1000] = true;
  if (d <= 0 && i < n && isdigit(s1[i])) {
    int v = 0;
    for (int k = i; k < n && isdigit(s1[k]); k++) {
      v = v * 10 + s1[k] - '0';
      if (dfs(s1, s2, n, m, k + 1, j, d + v))
        return true;
    }
    return false;
  }
  if (d >= 0 && j < m && isdigit(s2[j])) {
    int v = 0;
    for (int k = j; k < m && isdigit(s2[k]); k++) {
      v = v * 10 + s2[k] - '0';
      if (dfs(s1, s2, n, m, i, k + 1, d - v))
        return true;
    }
    return false;
  }
  if (d > 0)
    return j < m && dfs(s1, s2, n, m, i, j + 1, d - 1);
  if (d < 0)
    return i < n && dfs(s1, s2, n, m, i + 1, j, d + 1);
  return i < n && j < m && s1[i] == s2[j] && dfs(s1, s2, n, m, i + 1, j + 1, 0);
}

bool possiblyEquals(char *s1, char *s2) {
  memset(vis, false, sizeof(vis));
  int n = strlen(s1), m = strlen(s2);
  return dfs(s1, s2, n, m, 0, 0, 0);
}

int main() {
  char *s11 = "internationalization", *s21 = "i18n";
  char *s12 = "l123e", *s22 = "44";
  char *s13 = "a5b", *s23 = "c5b";
  bool r1 = possiblyEquals(s11, s21);
  bool r2 = possiblyEquals(s12, s22);
  bool r3 = possiblyEquals(s13, s23);
  printf("%d\n", r1);
  assert(r1 == true);
  printf("%d\n", r2);
  assert(r2 == true);
  printf("%d\n", r3);
  assert(r3 == false);
}
