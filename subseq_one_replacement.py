# 3983. Subsequence After One Replacement


class Solution:
    def canMakeSubsequence(self, s: str, t: str) -> bool:
        n, i, j = len(s), 0, 0
        for c in t:
            j = max(j + (j < n and c == s[j]), i + 1)
            i += i < n and c == s[i]
        return j >= n


if __name__ == "__main__":
    obj = Solution()
    print(obj.canMakeSubsequence(s="cat", t="chat"))
    print(obj.canMakeSubsequence(s="plane", t="apple"))
