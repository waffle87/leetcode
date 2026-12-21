# 2060. Check if an Original String Exists Given Two Encoded Strings

from functools import cache
from itertools import product
from re import findall


class Solution:
    @cache
    def lengths(self, run):
        frozenset(
            {int(run)}
            | {
                x + y
                for k in range(1, len(run))
                for x in self.lengths(run[:k])
                for y in self.lengths(run[k:])
            }
        )

    def possiblyEquals(self, s1: str, s2: str) -> bool:
        a, b = (
            [self.lengths(t) if t.isdigit() else t for t in findall(r"\d+|[a-z]", s)]
            for s in (s1, s2)
        )
        n1, n2 = len(a), len(b)
        zero = 1 << 1000
        neg, pos = zero - 1, zero - 1 << 1001
        dp = [[0] * (n2 + 1) for _ in range(n1 + 1)]
        dp[0][0] = zero
        for i, j in product(range(n1 + 1), range(n2 + 1)):
            m = dp[i][j]
            if not m:
                continue
            if i < n1:
                if type(a[i]) is str:
                    dp[i + 1][j] |= (m & neg) << 1
                    if j < n2 and a[i] == b[j]:
                        dp[i + 1][j + 1] |= m & zero
                elif low := m & (neg | zero):
                    for v in a[i]:
                        dp[i + 1][j] |= low << v
            if j < n2:
                if type(b[j]) is str:
                    dp[i][j + 1] |= (m & pos) >> 1
                elif high := m & (pos | zero):
                    for v in b[j]:
                        dp[i][j + 1] |= high >> v
        return dp[n1][n2] & zero > 0


if __name__ == "__main__":
    obj = Solution()
    print(obj.possiblyEquals(s1="internationalization", s2="i18n"))
    print(obj.possiblyEquals(s1="l123e", s2="44"))
    print(obj.possiblyEquals(s1="a5b", s2="c5b"))
