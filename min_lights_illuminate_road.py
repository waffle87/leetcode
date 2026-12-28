# 3964. Minimum Lights to Illuminate a Road

"""
you are given an integer array 'lights' of length 'n' representing positions
0 through 'n - 1' on a road. for each position 'i': if 'lights[i] = v' where
'v > 0' there is a working bulb at position 'i' that illuminates every
position from 'max(0, i - v)' to 'min(n - 1, i + v)' inclusively. if
'lights[i] = 0', there is no working bulb at position 'i'. a position is
visible if it is illuminated by at least one working bulb. you may install
additional bulbs at any position. each additional bulb installed at position
'j' illuminates positions 'max(0, j - 1)' to 'min(n - 1, j + 1)' inclusively.
return the minimum number of additional bulbs required to make every position
on the road visible.
"""

from itertools import accumulate


class Solution:
    def minLights(self, lights: list[int]) -> int:
        n = len(lights)
        diff = [0] * (n + 1)
        for i, j in enumerate(lights):
            if j:
                diff[max(0, i - j)] += 1
                diff[min(n, i + j + 1)] -= 1
        lit = list(accumulate(diff))
        ans, i = 0, 0
        while i < n:
            if lit[i]:
                i += 1
            else:
                ans += 1
                i += 3
        return ans


if __name__ == "__main__":
    obj = Solution()
    print(obj.minLights(lights=[0, 0, 0, 0]))
    print(obj.minLights(lights=[0, 0, 0, 2, 0]))
