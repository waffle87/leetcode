# 3738. Longest Non-Decreasing Subarray After Replacing at Most One Element
import numpy as np


class Solution:
    def longestSubarray(self, nums: list[int]) -> int:
        n = len(nums)
        a, idx = np.array(nums), np.arange(n)
        drop = np.flatnonzero(a[:-1] > a[1:])
        start = np.zeros(n, dtype=np.int64)
        start[drop + 1] = drop + 1
        end = np.full(n, n - 1)
        end[drop] = drop
        left = idx - np.maximum.accumulate(start) + 1
        right = np.minimum.accumulate(end[::-1])[::-1] - idx + 1
        glued = np.where(a[:-2] <= a[2:], left[:-2] + 1 + right[2:], 0)
        return int(max(min(left.max() + 1, n), glued.max(initial=0)))


if __name__ == "__main__":
    obj = Solution()
    print(obj.longestSubarray(nums=[1, 2, 3, 1, 2]))
    print(obj.longestSubarray(nums=[2, 2, 2, 2, 2]))
