// 1201. Ugly Number III
#include "leetcode.h"

typedef long long ll;

ll gcd(ll x, ll y) {
  while (y != 0) {
    ll tmp = y;
    y = x % y;
    x = tmp;
  }
  return x;
}

ll lcm(ll x, ll y) { return x / gcd(x, y) * y; }

ll count(ll x, ll a, ll b, ll c, ll lab, ll lac, ll lbc, ll labc) {
  return x / a + x / b + x / c - x / lab - x / lac - x / lbc + x / labc;
}

int nthUglyNumber(int n, int a, int b, int c) {
  ll lab = lcm(a, b);
  ll lac = lcm(a, c);
  ll lbc = lcm(b, c);
  ll labc = lcm(lab, c);
  ll low = 1, high = LLONG_MAX;
  while (low < high) {
    ll mid = low + (high - low) / 2;
    if (count(mid, a, b, c, lab, lac, lbc, labc) >= n)
      high = mid;
    else
      low = mid + 1;
  }
  return (int)low;
}

int main() {
  int r1 = nthUglyNumber(3, 2, 3, 5);
  int r2 = nthUglyNumber(4, 2, 3, 4);
  int r3 = nthUglyNumber(5, 2, 11, 13);
  printf("%d\n", r1);
  assert(r1 == 4);
  printf("%d\n", r2);
  assert(r2 == 6);
  printf("%d\n", r3);
  assert(r3 == 10);
}
