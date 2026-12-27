# 3894. Traffic Signal Color

"""
you are given an integer 'timer' representing the remaining time in seconds
of a traffic signal. the signal follows these rules: if 'timer == 0', the
signal is "Green", if 'timer == 30', the signaxl is "Orange", if '30 < timer
<= 90', the signal is "Red". return the current state of the signal. if none
of the above conditions are met, return "Invalid".
"""


class Solution:
    def trafficSignal(self, timer: int) -> str:
        return ["Invalid", "Green", "Orange", "Red"][
            (timer == 0) + 2 * (timer == 30) + 3 * (30 < timer) * (timer <= 90)
        ]


if __name__ == "__main__":
    obj = Solution()
    print(obj.trafficSignal(timer=60))
    print(obj.trafficSignal(timer=5))
