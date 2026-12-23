# 2262. Total Appeal of A String

"""
the appeal of a string is the number of distinct characters found in the
string. for example, the appeal of "aabca" is 3 because it has 3 distinct
characters 'a', 'b' and 'c'. given a string 's', return the total appeal of
along long its substrings. a substring is a contiguous sequence of characters
within a string.
"""

import numpy as np


class Solution:
    def appealSum(self, s: str) -> int:
        a = np.frombuffer(s.encode(), np.uint8)
        i = np.argsort(a, kind="stable")
        prev = np.roll(i, 1)
        prev[np.diff(a[i], prepend=0) > 0] = -1
        starts = i - prev
        ends = len(s) - i
        return int(starts @ ends)


if __name__ == "__main__":
    obj = Solution()
    print(obj.appealSum("abbca"))
    print(obj.appealSum("code"))
