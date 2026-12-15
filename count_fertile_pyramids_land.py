# 2088. Count Fertile Pyramids in a Land

"""
a farmer has a rectangular grid of land with 'm' rows and 'n' columns that
can be divided into unit cells. each cell is either fertile (represented by a
1) or barren (represented by a 0). all cells outside the grid are considered
barren. a pyamidal plot of land can be defined as a set of cells with the
following criteria: the number of cells in the set has to be greater than 1
and all cells must be fertile, and the apex of the pyramid is the topmost
cell of the pyramid. the height of a pyramid is the number of rows it covers.
let '(r, c)' be the apex of the pyramid and its height be 'h'. given a
0-indexed 'm x n' binary matrix 'grid' representing the farmland, return the
total number of pyramidal and inverse pyramidal plots that can be found in
'grid'.
"""


class Solution:
    def countPyramids(self, grid: list[list[int]]) -> int:
        width = len(grid[0]) + 1
        digits = bytes.maketrans(b"\0\1", b"01")

        def count(grid: list[list[int]]) -> int:
            land = int(b"0".join(bytes(row).translate(digits) for row in grid), 2)
            ans, prev = 0, land
            while prev:
                above = prev >> width
                curr = land & (above << 1) & above & (above >> 1)
                ans += curr.bit_count()
                prev = curr
            return ans

        return count(grid) + count(grid[::-1])


if __name__ == "__main__":
    obj = Solution()
    print(obj.countPyramids(grid=[[0, 1, 1, 0], [1, 1, 1, 1]]))
    print(obj.countPyramids(grid=[[1, 1, 1], [1, 1, 1]]))
    print(
        obj.countPyramids(
            grid=[[1, 1, 1, 1, 0], [1, 1, 1, 1, 1], [1, 1, 1, 1, 1], [0, 1, 0, 0, 1]]
        )
    )
