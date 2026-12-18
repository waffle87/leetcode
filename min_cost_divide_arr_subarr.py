# 3500. Minimum Cost to Divide Array Into Subarrays

"""
you are given two integer arrays 'nums' and 'cost' of the same size and an
integer 'k'. you can divide 'nums' into subarrays. the cost of the i'th
subarray consisting of elements 'nums[l..r]' is '(nums[0] + nums[1] + ...
nums[r] + k  i)  (cost[l] + cost[l + 1] + ... + cost[r])'. note that 'i'
represents the order of the sbuarray. return the minimum total cost possible
from any valid division.
"""

import numpy as np


class Solution:
    def minimumCost(self, nums: List[int], cost: List[int], k: int) -> int:
        n = len(nums)
        m = np.cumsum([0] + nums)
        s = np.cumsum(cost[::-1])[::-1]
        dp = np.zeros(n + 1, dtype=np.int64)
        for j in range(1, n + 1):
            dp[j] = (dp[:j] + (m[j] - m[:j] + k) * s[:j]).min()
        return int(dp[n])


if __name__ == "__main__":
    obj = Solution()
    print(obj.minimumCost(nums=[3, 1, 4], cost=[4, 6, 6], k=1))
    print(
        obj.minimumCost(
            nums=[4, 8, 5, 1, 14, 2, 2, 12, 1], cost=[7, 2, 8, 4, 2, 2, 1, 1, 2], k=7
        )
    )
