# 2097. Valid Arrangement of Pairs
from collections import Counter, defaultdict
from operator import itemgetter

"""
you are given a 0-indexed 2d integer array 'pairs' where 'pairs[i] =
[start_i, end_i]'. an arrangement of 'pairs' is valid for every index 'i'
where '1 <= i < pairs.length', we have 'end_i-1 == start_i'. return any valid
arrangement of 'pairs'. note, the inputs will be generated such that there
exists a valid arrangement of 'pairs'.
"""


class Solution:
    def validArrangement(self, pairs: list[list[int]]) -> list[list[int]]:
        into = defaultdict(list)
        for a, b in pairs:
            into[b].append(a)
        exits = Counter(map(itemgetter(0), pairs))
        prev = next((b for b in into if len(into[b]) > exits[b]), pairs[0][1])
        ans, stack = [], [prev]
        while stack:
            if starts := into[stack[-1]]:
                stack.append(starts.pop())
            else:
                a = stack.pop()
                if stack:
                    ans.append((a, stack[-1]))
        return ans


if __name__ == "__main__":
    obj = Solution()
    print(obj.validArrangement(pairs=[[5, 1], [4, 5], [11, 9], [9, 4]]))
    print(obj.validArrangement(pairs=[[1, 3], [3, 2], [2, 1]]))
    print(obj.validArrangement(pairs=[[1, 2], [1, 3], [2, 1]]))
