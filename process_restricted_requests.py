# 2076. Process Restricted Friend Requests


class Solution:
    def friendRequests(
        self, n: int, restrictions: list[list[int]], requests: list[list[int]]
    ) -> list[bool]:
        parent = list(range(n))

        def find(i):
            while parent[i] != i:
                parent[i] = i = parent[parent[i]]
            return i

        friends = [1 << i for i in range(n)]
        banned = [0] * n
        for x, y in restrictions:
            banned[x] |= 1 << y
            banned[y] |= 1 << x

        ans = []
        for u, v in requests:
            u, v = find(u), find(v)
            ok = not friends[u] & banned[v]
            if ok:
                parent[v] = u
                friends[u] |= friends[v]
                banned[u] |= banned[v]
            ans.append(ok)
        return ans


if __name__ == "__main__":
    obj = Solution()
    print(obj.friendRequests(n=3, restrictions=[[0, 1]], requests=[[0, 2], [2, 1]]))
    print(obj.friendRequests(n=3, restrictions=[[0, 1]], requests=[[1, 2], [0, 2]]))
    print(
        obj.friendRequests(
            n=5,
            restrictions=[[0, 1], [1, 2], [2, 3]],
            requests=[[0, 4], [1, 2], [3, 1], [3, 4]],
        )
    )
