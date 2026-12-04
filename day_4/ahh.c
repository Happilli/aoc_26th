#include <stdio.h>
#include <string.h>

int works(const char *s, int n, int p) {
  for (int slot = 0; slot < p; slot++) {
    char color = '?';
    for (int i = slot; i < n; i += p) {
      if (s[i] == '?') {
        continue;
      }
      if (color == '?') {
        color = s[i];
      } else if (color != s[i]) {
        return 0;
      }
    }
  }
  return 1;
}
int main(int argc, char *argv[]) {
  (void)argc;
  (void)argv;
  FILE *fp = fopen("./input.txt", "r");

  char *line = NULL;
  size_t cap = 0;
  int total = 0;
  while (getline(&line, &cap, fp) != -1) {
    line[strcspn(line, "\n")] = '\0';
    if (line[0] == '\0') {
      continue;
    }
    int p = 1;
    while (!works(line, strlen(line), p)) {
      p++;
    }
    total += p;
    printf("%d: %s\n", p, line);
  }
  printf("%d\n", total);

  return 0;
}
