# 1844. Replace All Digits with Characters


class Solution:
    def replaceDigits(self, s: str) -> str:
        b = bytearray(s, "ascii")
        for i in range(1, len(b), 2):
            b[i] += b[i - 1] - 48
        return b.decode()


if __name__ == "__main__":
    obj = Solution()
    print(obj.replaceDigits(s="a1c1e1"))
    print(obj.replaceDigits(s="a1b2c3d4e"))
