#include <stdio.h>
#include <stdlib.h>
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
  char *giant = NULL;
  int n = 0;
  while (getline(&line, &cap, fp) != -1) {
    line[strcspn(line, "\n")] = '\0';
    if (line[0] == '\0') {
      continue;
    }
    int len = strlen(line);
    giant = realloc(giant, len + 1 + n);
    memcpy(giant + n, line, len);
    n += len;
    giant[n] = '\0';
  }
  int p = 1;
  while (!works(giant, n, p)) {
    p++;
  }
  printf("%s-> %d\n", giant, p);

  return 0;
}
