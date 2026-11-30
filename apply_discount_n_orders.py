#  1357. Apply Discount Every n Orders
from itertools import cycle
from math import sumprod


class Cashier:
    def __init__(self, n: int, discount: int, products: list[int], prices: list[int]):
        self.price = dict(zip(products, prices)).get
        self.percents = cycle([100] * (n - 1) + [100 - discount])

    def getBill(self, product: list[int], amount: list[int]) -> float:
        return sumprod(map(self.price, product), amount) * next(self.percents) / 100


if __name__ == "__main__":
    obj = Cashier(3, 50, [1, 2, 3, 4, 5, 6, 7], [100, 200, 300, 400, 300, 200, 100])
    print(obj.getBill([1, 2], [1, 2]))
    print(obj.getBill([3, 7], [10, 10]))
    print(obj.getBill([1, 2, 3, 4, 5, 6, 7], [1, 1, 1, 1, 1, 1, 1]))
    print(obj.getBill([4], [10]))
    print(obj.getBill([7, 3], [10, 10]))
    print(obj.getBill([7, 5, 3, 1, 6, 4, 2], [10, 10, 10, 9, 9, 9, 7]))
    print(obj.getBill([2, 3, 5], [5, 3, 2]))
