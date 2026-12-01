#include <stdio.h>
#include <stdlib.h>

int compare(const void *a, const void *b) {
  const int *ca = a;
  const int *cb = b;

  int first = *ca;
  int sec = *cb;

  if (first < sec) {
    return -1;
  }
  if (first > sec) {
    return 1;
  }

  return 0;
}

int main(int argc, char *argv[]) {
  (void)argc;
  (void)argv;
  FILE *f = fopen("./input.txt", "r");

  int cap = 1024;
  int v, n = 0;
  int *nums = malloc(cap * sizeof(int));
  while (fscanf(f, "%d", &v) == 1) {
    if (n == cap) {
      cap = cap * 2;
      nums = realloc(nums, cap * sizeof(int));
    }
    nums[n] = v;
    n++;
  }
  fclose(f);
  qsort(nums, n, sizeof(int), compare);

  int i = 0;
  int topId[3] = {0, 0, 0};
  int topCount[3] = {9998, 9998, 9998};

  while (i < n) {
    int j = i;
    while (j < n && nums[j] == nums[i]) {
      j++;
    }
    int id = nums[i];
    int count = j - i;
    // printf("%d x%d\n", id, count);
    i = j;
    int pos = 3;
    while (pos > 0 && count < topCount[pos - 1]) {
      pos--;
    }
    if (pos < 3) {
      for (int k = 2; k > pos; k--) {
        topCount[k] = topCount[k - 1];
        topId[k] = topId[k - 1];
      }
      topCount[pos] = count;
      topId[pos] = id;
    }
  }
  free(nums);
  printf("%d x%d\n", topId[0], topCount[0]);
  printf("%d x%d\n", topId[1], topCount[1]);
  printf("%d x%d\n", topId[2], topCount[2]);
  printf("%d\n", topId[0] * topId[1] * topId[2]);

  return 0;
}
