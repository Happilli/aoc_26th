// red (r), orange (o), yellow (y), green (g), blue (b), and violet (v).
#include <stdio.h>

int main(int argc, char *argv[]) {
  (void)argc;
  (void)argv;
  FILE *fp = fopen("./input.txt", "r");

  int lookup[256];
  for (int i = 0; i < 256; i++) {
    lookup[i] = -1;
  }

  lookup['r'] = 0;
  lookup['o'] = 1;
  lookup['y'] = 2;
  lookup['g'] = 3;
  lookup['b'] = 4;
  lookup['v'] = 5;
  int count[6] = {0, 0, 0, 0, 0, 0};
  int n = 0;
  int c;
  int total = 0, pos = 0;
  while ((c = fgetc(fp)) != EOF) {
    int t = lookup[c];
    if (t == -1) {
      continue;
    }
    count[t]++;
    n++;
  }
  for (int i = 0; i < 6; i++) {
    int t = (6 - i) % 6;
    // printf("%d\n", xplicit);
    int d = (t - pos + 6) % 6;
    if (d == 0) {
      d = 6;
    }
    total += d + 6 * (count[t] - 1);
    pos = t;
  }
  printf("\n");
  printf("%d\n", n);
  printf("%d\n", total);
  return 0;
}
