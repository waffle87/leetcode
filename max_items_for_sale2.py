# 3947. Maximum Number of Items From Sale II
import numpy as np


class Solution:
    def maximumSaleItems(self, items: List[List[int]], budget: int) -> int:
        factors, prices = (
            np.fromiter(chain.from_iterable(items), int, 2 * len(items))
            .reshape(-1, 2)
            .T
        )
        have = np.bincount(factors).tolist()
        deals = cache(lambda factor: sum(have[factor::factor]) - 1)

        cheapest = int(prices.min())
        order = np.argsort(prices)[: (prices < 2 * cheapest).sum()]
        copies = 0
        for price, factor in zip(prices[order].tolist(), factors[order].tolist()):
            if price > budget:
                break
            pairs = min(deals(factor), budget // price)
            copies += 2 * pairs
            budget -= pairs * price
        return copies + budget // cheapest


if __name__ == "__main__":
    obj = Solution()
    print(obj.maximumSaleItems(items=[[1, 6], [2, 4], [3, 5]], budget=19))
    print(
        obj.maximumSaleItems(
            items=[[2, 8], [1, 10], [6, 6], [4, 12], [5, 20], [5, 17]], budget=35
        )
    )
