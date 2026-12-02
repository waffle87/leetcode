#  1202. Smallest String With Swaps


from collections import defaultdict


class DSU:
    def __init__(self, n: int) -> None:
        self.parent = list(range(n))
        self.rank = [0] * n

    def find(self, x: int) -> int:
        parent = self.parent
        while parent[x] != x:
            parent[x] = x = parent[parent[x]]
        return x

    def union(self, x: int, y: int) -> None:
        x, y = self.find(x), self.find(y)
        if x == y:
            return
        if self.rank[x] < self.rank[y]:
            x, y = y, x
        self.parent[y] = x
        if self.rank[x] == self.rank[y]:
            self.rank[x] += 1


class Solution:
    def smallestStringWithSwaps(self, s: str, pairs: list[list[int]]) -> str:
        dsu = DSU(len(s))
        for x, y in pairs:
            dsu.union(x, y)
        root = list(map(dsu.find, range(len(s))))
        letters = defaultdict(list)
        for r, c in zip(root, s):
            letters[r].append(c)
        for c in letters.values():
            c.sort(reverse=True)
        return "".join(letters[r].pop() for r in root)


if __name__ == "__main__":
    obj = Solution()
    print(obj.smallestStringWithSwaps(s="dcab", pairs=[[0, 3], [1, 2]]))
    print(obj.smallestStringWithSwaps(s="dcab", pairs=[[0, 3], [1, 2], [0, 2]]))
    print(obj.smallestStringWithSwaps(s="cba", pairs=[[0, 1], [1, 2]]))
