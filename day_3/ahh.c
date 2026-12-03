#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
  (void)argc;
  (void)argv;
  FILE *fp = fopen("./input.txt", "r");

  char *line = NULL;
  char **grid = NULL;

  int rows = 0;
  size_t cap = 0;
  while (getline(&line, &cap, fp) != -1) {
    line[strcspn(line, "\n")] = '\0';
    grid = realloc(grid, sizeof(char *) * (rows + 1));
    grid[rows] = strdup(line);
    rows++;
  }

  int cols = strlen(grid[0]);
  printf("%d x %d\n", rows, cols);

  int count = 0;
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      if (grid[i][j] == '#') {
        count++;
      }
    }
  }
  printf("%d\n", count);

  int sqr = 0;
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      if (grid[i][j] != '#') {
        continue;
      }
      for (int k = 1; k + i < rows && k + j < cols; k++) {
        if ((grid[i + k][j] == '#') && (grid[i][j + k] == '#') &&
            (grid[i + k][j + k] == '#')) {
          sqr++;
        }
      }
    }
  }
  printf("%d\n", sqr);
  return 0;
}
