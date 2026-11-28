// 3947. Maximum Number of Items From Sale II
#include "leetcode.h"

struct heap_node {
  int price;
  int idx;
};

struct min_heap {
  struct heap_node *data;
  int size;
};

void swap(struct heap_node *a, struct heap_node *b) {
  struct heap_node tmp = *a;
  *a = *b;
  *b = tmp;
}

void push(struct min_heap *h, int price, int idx) {
  int i = h->size++;
  h->data[i].price = price;
  h->data[i].idx = idx;
  while (i > 0) {
    int parent = (i - 1) / 2;
    if (h->data[parent].price > h->data[i].price) {
      swap(&h->data[parent], &h->data[i]);
      i = parent;
    } else
      break;
  }
}

struct heap_node pop(struct min_heap *h) {
  struct heap_node root = h->data[0];
  h->data[0] = h->data[--h->size];
  int i = 0;
  while (2 * i + 1 < h->size) {
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    int smallest = i;
    if (h->data[left].price < h->data[smallest].price)
      smallest = left;
    if (right < h->size && h->data[right].price < h->data[smallest].price)
      smallest = right;
    if (smallest != i) {
      swap(&h->data[i], &h->data[smallest]);
      i = smallest;
    } else
      break;
  }
  return root;
}

int maximumSaleItems(int **items, int itemsSize, int *itemsColSize,
                     int budget) {
  int n = itemsSize, min = INT_MAX, max = 0;
  for (int i = 0; i < n; i++) {
    max = fmax(max, items[i][0]);
    min = fmin(min, items[i][1]);
  }
  int *cnt = (int *)calloc(max + 1, sizeof(int));
  for (int i = 0; i < n; i++)
    cnt[items[i][0]]++;
  int *arr = (int *)calloc(n, sizeof(int));
  int *factors = (int *)malloc((max + 1) * sizeof(int));
  for (int i = 0; i <= max; i++)
    factors[i] = -1;
  for (int i = 0; i < n; i++) {
    int f = items[i][0];
    if (items[i][1] >= min * 2)
      continue;
    if (factors[f] == -1) {
      int cnt_f = 1, cnt_val = 0;
      while ((long long)f * cnt_f <= max) {
        cnt_val += cnt[f * cnt_f];
        cnt_f++;
      }
      cnt_val--;
      arr[i] = cnt_val;
      factors[f] = cnt_val;
    } else
      arr[i] = factors[f];
  }
  struct min_heap heap = {.data = (struct heap_node *)malloc(n * sizeof(int)),
                          .size = 0};
  for (int i = 0; i < n; i++)
    if (arr[i] != 0)
      push(&heap, items[i][1], i);
  long long sum = 0;
  while (heap.size > 0) {
    struct heap_node node = pop(&heap);
    int price = node.price, i = node.idx;
    long long q = arr[i];
    q = fmin(q, (int)(budget / price));
    budget -= (int)(q * price);
    sum += (q * 2);
  }
  long long ans = sum + (long long)budget / min;
  free(cnt);
  free(arr);
  free(factors);
  free(heap.data);
  return (int)ans;
}

int main() {
  int i1i[3][2] = {{1, 6}, {2, 4}, {3, 5}};
  int i2i[6][2] = {{2, 8}, {1, 10}, {6, 6}, {4, 12}, {5, 20}, {5, 17}};
  struct two_d_arr *i1 =
      two_d_arr_init(ARRAY_SIZE(i1i), ARRAY_SIZE(i1i[0]), i1i);
  struct two_d_arr *i2 =
      two_d_arr_init(ARRAY_SIZE(i2i), ARRAY_SIZE(i2i[0]), i2i);
  int r1 = maximumSaleItems(i1->arr, i1->row_size, i1->col_size, 19);
  int r2 = maximumSaleItems(i2->arr, i2->row_size, i2->col_size, 35);
  printf("%d\n", r1);
  assert(r1 == 5);
  printf("%d\n", r2);
  assert(r2 == 7);
  two_d_arr_free(i1);
  two_d_arr_free(i2);
}
