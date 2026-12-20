# 3545. Minimum Deletions for At Most K Distinct Characters

"""
you are given a string 's' consisting of lowercase english letters and an
integer 'k'. your task is to delete some of the characters in the string so
that the number of distinct characters i nthe resulting string is at most
'k'. return the minimum number of deletions required to achieve this.
"""

from collections import Counter


class Solution:
    def minDeletion(self, s: str, k: int) -> int:
        return sum(sorted(Counter(s).values(), reverse=True)[k:])


if __name__ == "__main__":
    obj = Solution()
    print(obj.minDeletion(s="abc", k=2))
    print(obj.minDeletion(s="aabb", k=2))
    print(obj.minDeletion(s="yyyzz", k=1))
