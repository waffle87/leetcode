// 1357. Apply Discount Every n Orders
#include "leetcode.h"

typedef struct {
  int n;
  int discount;
  int cnt;
  int price[201];
} Cashier;

Cashier *cashierCreate(int n, int discount, int *products, int productsSize,
                       int *prices, int pricesSize) {
  Cashier *obj = (Cashier *)calloc(1, sizeof(Cashier));
  obj->n = n;
  obj->discount = discount;
  obj->cnt = 0;
  for (int i = 0; i < productsSize; i++)
    obj->price[products[i]] = prices[i];
  return obj;
}

double cashierGetBill(Cashier *obj, int *product, int productSize, int *amount,
                      int amountSize) {
  obj->cnt++;
  double total = 0;
  for (int i = 0; i < productSize; i++)
    total += obj->price[product[i]] * amount[i];
  if (!(obj->cnt % obj->n))
    total = total * (100 - obj->discount) / 100.0;
  return total;
}

void cashierFree(Cashier *obj) { free(obj); }

int main() {
  int prod1[] = {1, 2, 3, 4, 5, 6, 7};
  int pric1[] = {100, 200, 300, 400, 300, 200, 100};

  Cashier *obj =
      cashierCreate(3, 50, prod1, ARRAY_SIZE(prod1), pric1, ARRAY_SIZE(pric1));
  int prod2[] = {1, 2};
  int amnt1[] = {1, 2};
  double r1 =
      cashierGetBill(obj, prod2, ARRAY_SIZE(prod2), amnt1, ARRAY_SIZE(amnt1));
  printf("%f\n", r1);
  assert(r1 == 500.0);

  int prod3[] = {3, 7};
  int amnt2[] = {10, 10};
  double r2 =
      cashierGetBill(obj, prod3, ARRAY_SIZE(prod3), amnt2, ARRAY_SIZE(amnt2));
  printf("%f\n", r2);
  assert(r2 == 4000.0);

  int prod4[] = {1, 2, 3, 4, 5, 6, 7};
  int amnt3[] = {1, 1, 1, 1, 1, 1, 1};
  double r3 =
      cashierGetBill(obj, prod4, ARRAY_SIZE(prod4), amnt3, ARRAY_SIZE(amnt3));
  printf("%f\n", r3);
  assert(r3 == 800.0);

  int prod5[] = {4};
  int amnt4[] = {10};
  double r4 =
      cashierGetBill(obj, prod5, ARRAY_SIZE(prod5), amnt4, ARRAY_SIZE(amnt4));
  printf("%f\n", r4);
  assert(r4 == 4000.0);

  int prod6[] = {7, 3};
  int amnt5[] = {10, 10};
  double r5 =
      cashierGetBill(obj, prod6, ARRAY_SIZE(prod6), amnt5, ARRAY_SIZE(amnt5));
  printf("%f\n", r5);
  assert(r5 == 4000.0);

  int prod7[] = {7, 5, 3, 1, 6, 4, 2};
  int amnt6[] = {10, 10, 10, 9, 9, 9, 7};
  double r6 =
      cashierGetBill(obj, prod7, ARRAY_SIZE(prod7), amnt6, ARRAY_SIZE(amnt6));
  printf("%f\n", r6);
  assert(r6 == 7350.0);

  int prod8[] = {2, 3, 5};
  int amnt7[] = {5, 3, 2};
  double r7 =
      cashierGetBill(obj, prod8, ARRAY_SIZE(prod8), amnt7, ARRAY_SIZE(amnt7));
  printf("%f\n", r7);
  assert(r7 == 2500.0);

  cashierFree(obj);
}
