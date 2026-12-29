# 3530. Maximum Profit from Valid Topological Order in DAG

"""
you are given a directed acyclic graph with 'n' nodes labeled from 0 to 'n -
1', represented by a 2d array 'edges' where 'edges[i] = [u_i, v_i]' indicates
a directed edge from node 'u_i' to 'v_i'. each node has an associated score
given in an array 'score' where 'score[i]' represents the score of node 'i'.
you must process the nodes in a valid topological order. each node is
assigned a 1-based position in the processing order. the profit is calculated
by summing up the product of each node's score and its position in the
ordering. return the maximum possible profit achievable with an optimal
toplogical order.
"""


class Solution:
    def maxProfit(self, n: int, edges: list[list[int]], score: list[int]) -> int:
        pre = [0] * n
        for u, v in edges:
            pre[v] |= 1 << u
        dp = [-float("inf")] * (1 << n)
        dp[0] = 0
        for mask in range(1 << n):
            if dp[mask] == -float("inf"):
                continue
            vis = bin(mask).count("1")
            for num in range(n):
                if not (mask & (1 << num)) and (pre[num] & mask) == pre[num]:
                    new = mask | (1 << num)
                    val = dp[mask] + (vis + 1) * score[num]
                    dp[new] = max(dp[new], val)
        return dp[-1]


if __name__ == "__main__":
    obj = Solution()
    print(obj.maxProfit(n=2, edges=[[0, 1]], score=[2, 3]))
    print(obj.maxProfit(n=3, edges=[[0, 1], [0, 2]], score=[1, 6, 3]))
