# 3842. Toggle Light Bulbs

"""
you are given an array 'bulbs' of integers between 1 and 100. there are 100
light bulbs numbered from 1 to 100. all of them are switched off initially.
for each element 'bulb[i]' in the array 'bulbs', if the 'bulb[i]' light bulb
is currently switched off, switch it on. otherwise, switch it off. return the
list of integers denoting the light bulbs that are on in the end, sorted in
ascending order.
"""


class Solution:
    def toggleLightBulbs(self, bulbs: list[int]) -> list[int]:
        mask = 0
        for b in bulbs:
            mask ^= 1 << b
        return [i for i in range(1, 101) if mask >> i & 1]


if __name__ == "__main__":
    obj = Solution()
    print(obj.toggleLightBulbs(bulbs=[10, 30, 20, 10]))
    print(obj.toggleLightBulbs(bulbs=[100, 100]))
