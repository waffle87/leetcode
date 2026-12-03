# 1203. Sort Items by Groups Respecting Dependencies

"""
there are 'n' items in each belonging to zero or one of 'm' groups where
'group[i]' is the group that the i'th item beglons to and it's equal to '-1'
if the i'th item beglongs to no group. the items and the groups are zero
indexed. a group can have no item belonging to it. return a sorted list of
the items such that
- the items that belong to the same group are next to each other in the
sorted list
- there are some relations between these items where 'beforeItems[i]' is a
list containing all the items that should come before the i'th item in the
sorted array (to the left of the i'th item) return any solution if there is
more than one solution and return an empty list if there is no solution.
"""


class Solution:
    def sortItems(
        self, n: int, m: int, group: list[int], beforeItems: list[list[int]]
    ) -> list[int]:
        def toposort(before):
            after = [[] for _ in before]
            for v, earlier in enumerate(before):
                for u in earlier:
                    after[u].append(v)
            need = list(map(len, before))
            ready = [v for v, count in enumerate(need) if not count]
            for u in ready:
                for v in after[u]:
                    need[v] -= 1
                    if not need[v]:
                        ready.append(v)
            return ready if len(ready) == len(before) else []

        group = [g if g >= 0 else m + i for i, g in enumerate(group)]
        before_groups = [[] for _ in range(m + n)]
        for i, g in enumerate(group):
            before_groups[g] += [group[j] for j in beforeItems[i] if group[j] != g]
        items, groups = toposort(beforeItems), toposort(before_groups)
        rank = {g: r for r, g in enumerate(groups)}
        return sorted(items, key=lambda i: rank[group[i]]) if items and groups else []


if __name__ == "__main__":
    obj = Solution()
    print(
        obj.sortItems(
            n=8,
            m=2,
            group=[-1, -1, 1, 0, 0, 1, 0, -1],
            beforeItems=[[], [6], [5], [6], [3, 6], [], [], []],
        )
    )
    print(
        obj.sortItems(
            n=8,
            m=2,
            group=[-1, -1, 1, 0, 0, 1, 0, -1],
            beforeItems=[[], [6], [5], [6], [3], [], [4], []],
        )
    )
