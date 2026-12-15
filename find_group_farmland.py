# 1992. Find All Groups of Farmland

"""
given a 0-indexed 'm  n' binary matrix 'land' where a 0 represents a hectare
of forested land and a 1 represents a hectare of farmland. to keep the land
organised, there are designated rectangular areas of hectares that consist
entirely of farmland. these rectangular areas are called groups. no two
groups are adjacent, meaning farmland in one group is not four directionally
adjacent to another farmland in another group. return a 2d array containing
the 4 length arrays described above for each group o farmland in 'land'.
"""


class Solution:
    def findFarmland(self, land: list[list[int]]) -> list[list[int]]:
        rows, cols = len(land), len(land[0])
        ans, top, right = [], {}, {}
        for r, row in enumerate(land):
            c = 0
            while c < cols:
                if row[c]:
                    if r == 0 or not land[r - 1][c]:
                        c2 = c
                        while c2 + 1 < cols and row[c2 + 1]:
                            c2 += 1
                        top[c], right[c] = r, c2
                    if r == rows - 1 or not land[r + 1][c]:
                        ans.append([top[c], c, r, right[c]])
                    c = right[c]
                c += 1
        return ans


if __name__ == "__main__":
    obj = Solution()
    print(obj.findFarmland(land=[[1, 0, 0], [0, 1, 1], [0, 1, 1]]))
    print(obj.findFarmland(land=[[1, 1], [1, 1]]))
    print(obj.findFarmland(land=[[0]]))
