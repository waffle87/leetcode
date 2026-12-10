# 2295. Replace Elements in an Array


class Solution:
    def arrayChange(self, nums: list[int], operations: list[list[int]]) -> list[int]:
        final = {}
        for old, new in reversed(operations):
            final[old] = final.get(new, new)
        return [final.get(old, old) for old in nums]


if __name__ == "__main__":
    obj = Solution()
    print(obj.arrayChange(nums=[1, 2, 4, 6], operations=[[1, 3], [4, 7], [6, 1]]))
    print(obj.arrayChange(nums=[1, 2], operations=[[1, 3], [2, 1], [3, 2]]))
