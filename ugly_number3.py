# 1201. Ugly Number III
from math import lcm


class Solution:
    def nthUglyNumber(self, n: int, a: int, b: int, c: int) -> int:
        ab, ac, bc, abc = lcm(a, b), lcm(a, c), lcm(b, c), lcm(a, b, c)

        def cnt(x):
            return x // a + x // b + x // c - x // ab - x // bc - x // ac + x // abc

        x = n * abc // cnt(abc)
        x = max(x // a * a, x // b * b, x // c * c)
        have = cnt(x)
        while have < n:
            x = min(x - x % a + a, x - x % b + b, x - x % c + c)
            have += 1
        while have > n:
            x -= 1
            x = max(x // a * a, x // b * b, x // c * c)
            have -= 1
        return x


if __name__ == "__main__":
    obj = Solution()
    print(obj.nthUglyNumber(3, 2, 3, 5))
    print(obj.nthUglyNumber(4, 2, 3, 4))
    print(obj.nthUglyNumber(5, 2, 11, 13))
