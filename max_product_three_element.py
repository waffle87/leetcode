# 3732. Maximum Product of Three Elements After One Replacement

from heapq import nlargest
from math import prod


class Solution:
    def maxProduct(self, nums: list[int]) -> int:
        return prod(nlargest(2, map(abs, nums))) * (10**5)


if __name__ == "__main__":
    obj = Solution()
    print(obj.maxProduct(nums=[-5, 7, 0]))
    print(obj.maxProduct(nums=[-4, -2, -1, -3]))
    print(obj.maxProduct(nums=[0, 10, 0]))
