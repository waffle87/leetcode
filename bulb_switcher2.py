# 672. Bulb Switcher II

"""
there is a room with 'n' bulbs labeled from 1 to 'n' that all are turn on
initially, and four buttons on the wall. each of the four buttons has a
different functionality where button 1 flips the status of all bulbs, button
2 flips the status of all the bulbs with even labels, button 33 flips the
status of all the bulbs with odd labels, button 4 flips the status of all the
bulbs labeled 'j = 3k + 1' where 'k = 0, 1, 2'. you must make exactly
'presses' button presses in total. given the two integers 'n' and 'presses',
return the number of different possible statuses after performing all
'presses' to button presses.
"""

from itertools import product


class Solution:
    def flipLights(self, n: int, presses: int) -> int:
        vis = set()
        switches = [
            int("111111"[-n:], 2),
            int("101010"[-n:], 2),
            int("010101"[-n:], 2),
            int("001001"[-n:], 2),
        ]
        for ops in product((0, 1), repeat=4):
            if sum(ops) % 2 == presses % 2 and sum(ops) <= presses:
                bulbs = int("111111", 2)
                for i, op in enumerate(ops):
                    if op == 1:
                        bulbs ^= switches[i]
                vis.add(bulbs)
        return len(vis)


if __name__ == "__main__":
    obj = Solution()
    print(obj.flipLights(1, 1))
    print(obj.flipLights(2, 1))
    print(obj.flipLights(3, 1))
