# 3561. Resulting String After Adjacent Removals


class Solution:
    def resultingString(self, s: str) -> str:
        ans = bytearray()
        for i in s.encode():
            if ans and (ans[-1] - i) % 26 in (1, 25):
                ans.pop()
            else:
                ans.append(i)
        return ans.decode()


if __name__ == "__main__":
    obj = Solution()
    print(obj.resultingString(s="abc"))
    print(obj.resultingString(s="adcb"))
    print(obj.resultingString(s="zadb"))
