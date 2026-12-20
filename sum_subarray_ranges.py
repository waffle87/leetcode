# 2104. Sum of Subarray Ranges

"""
you are given an integer array 'nums'. the range of a subarray of 'nums' is
the difference between the largest and smallest elements in the subarray.
return the sum of all subarray ranges of 'nums'.
"""


class Solution:
    def subArrayRanges(self, nums: list[int]) -> int:
        ans, curr = 0, 0
        high, low = [], []
        for i in nums:
            cnt = 1
            while high and high[-1][0] <= i:
                v, c = high.pop()
                curr += (i - v) * c
                cnt += c
            high.append((i, cnt))
            cnt = 1
            while low and low[-1][0] >= i:
                v, c = low.pop()
                curr += (v - i) * c
                cnt += c
            low.append((i, cnt))
            ans += curr
        return ans


if __name__ == "__main__":
    obj = Solution()
    print(obj.subArrayRanges(nums=[1, 2, 3]))
    print(obj.subArrayRanges(nums=[1, 3, 3]))
    print(obj.subArrayRanges(nums=[4, -2, -3, 4, 1]))
