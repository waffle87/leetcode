# 1961. Check If String Is a Prefix of Array

"""
given a string 's' and an array of strings 'words', determine whether 's' is
a prefix string of 'words'. a string 's' is a prefix string of 'words' if 's'
can be made by concatenating the first 'k' strings in 'words' for some
positive 'k' no larger than 'words.length'. return true if 's' is a prefix
string of 'words' and false otherwise.
"""


class Solution:
    def isPrefixString(self, s: str, words: list[str]) -> bool:
        i = 0
        for j in words:
            if not s.startswith(j, i):
                return False
            i += len(j)
            if i == len(s):
                return True
        return False


if __name__ == "__main__":
    obj = Solution()
    print(
        obj.isPrefixString(s="iloveleetcode", words=["i", "love", "leetcode", "apples"])
    )
    print(
        obj.isPrefixString(s="iloveleetcode", words=["apples", "i", "love", "leetcode"])
    )
