# 3884. First Matching Character From Both Ends


class Solution:
    def firstMatchingIndex(self, s: str) -> int:
        return next((i for i in range(len(s) // 2 + 1) if s[i] == s[~i]), -1)


if __name__ == "__main__":
    obj = Solution()
    print(obj.firstMatchingIndex(s="abcacbd"))
    print(obj.firstMatchingIndex(s="abc"))
    print(obj.firstMatchingIndex(s="abcdab"))
