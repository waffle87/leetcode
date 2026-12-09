#  2301. Match Substring After Replacement


class Solution:
    def matchReplacement(self, s: str, sub: str, mappings: list[list[str]]) -> bool:
        masks, bit = [0] * 128, 1
        for i in sub.encode():
            masks[i] |= bit
            bit <<= 1
        base = masks.copy()
        for i, j in mappings:
            masks[ord(j)] |= base[ord(i)]
        target, state = bit >> 1, 0
        for i in s.encode():
            state = ((state << 1) | 1) & masks[i]
            if state & target:
                return True
        return False


if __name__ == "__main__":
    obj = Solution()
    print(
        obj.matchReplacement(
            s="fool3e7bar", sub="leet", mappings=[["e", "3"], ["t", "7"], ["t", "8"]]
        )
    )
    print(obj.matchReplacement(s="fooleetbar", sub="f00l", mappings=[["o", "0"]]))
    print(
        obj.matchReplacement(
            s="Fool33tbaR",
            sub="leetd",
            mappings=[["e", "3"], ["t", "7"], ["t", "8"], ["d", "b"], ["p", "b"]],
        )
    )
