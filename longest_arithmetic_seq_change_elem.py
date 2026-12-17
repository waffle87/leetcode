# 3872. Longest Arithmetic Sequence After Changing At Most One Element
from math import nan

import numpy as np


class Solution:
    def longestArithmetic(self, nums: list[int]) -> int:
        d = np.diff(nums, prepend=nan, append=nan)
        j = np.arange(len(d))

        def runs(d):
            return j - np.maximum.accumulate(j * (d != np.roll(d, 1))) + 1

        left, right = runs(d), runs(d[::-1])[::-1]
        s = d[1:-2] + d[2:-1]
        l = left[:-3] * (2 * d[:-3] == s)
        r = right[3:] * (2 * d[3:] == s)
        return int(min(max(left.max() + 1, (l + 2 + r).max()), len(nums) - 1)) + 1


if __name__ == "__main__":
    obj = Solution()
    print(obj.longestArithmetic(nums=[9, 7, 5, 10, 1]))
    print(obj.longestArithmetic(nums=[1, 2, 6, 7]))
