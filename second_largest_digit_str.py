# 1796. Second Largest Digit in a String

"""
given an alphanumeric string 's' return the second largest numerical digit
that appears in 's', or otherwise return -1 if it does not exist. an
alphanumeric string is a string consisting of lowercase english letters and
digits.
"""


class Solution:
    def secondHighest(self, s: str) -> int:
        vis = False
        for i in "9876543210":
            if i in s:
                if vis:
                    return int(i)
                vis = True
        return -1


if __name__ == "__main__":
    obj = Solution()
    print(obj.secondHighest(s="dfa12321afd"))
    print(obj.secondHighest(s="abc1111"))
