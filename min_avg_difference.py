# 2256. Minimum Average Difference
import numpy as np


class Solution:
    def minimumAverageDifference(self, nums: list[int]) -> int:
        left = np.cumsum(nums)
        k = np.arange(1, len(nums) + 1)
        right = (left[-1] - left) // np.maximum(len(nums) - k, 1)
        return int(np.abs(left // k - right).argmin())


if __name__ == "__main__":
    obj = Solution()
    print(obj.minimumAverageDifference(nums=[2, 5, 3, 9, 5, 3]))
    print(obj.minimumAverageDifference(nums=[0]))
