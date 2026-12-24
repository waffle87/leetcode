# 319. Bulb Switcher

"""
there are 'n' light bulbs that are initially off. you first turn on all the
bulbs, then you turn off every second bulb. on the third round, you toggle
every third bulb (turning on if it is off or vice-versa). for the i'th round,
you toggle every 'i' bulb for the n'th round, you only toggle the last bulb.
return the number that on after 'n'
"""

from math import isqrt


class Solution:
    def bulbSwitch(self, n: int) -> int:
        return isqrt(n)


if __name__ == "__main__":
    obj = Solution()
    print(obj.bulbSwitch(n=3))
    print(obj.bulbSwitch(n=0))
    print(obj.bulbSwitch(n=1))
