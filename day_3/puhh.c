/*
.p...
....q
.....
s....
...r.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  int x, y;
} Point;

Point add(Point a, Point b) { return (Point){a.x + b.x, a.y + b.y}; }
Point rot(Point v) { return (Point){v.y, -v.x}; }

int is_tree(char **grid, Point p) { return grid[p.x][p.y] == '#'; }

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
      Point p = {i, j};
      if (!is_tree(grid, p)) {
        continue;
      }
      for (int dx = 1; dx <= j && i + dx < rows; dx++) {
        int max_dy = rows - i - dx;
        if (cols - j < max_dy) {
          max_dy = cols - j;
        }
        for (int dy = 0; dy < max_dy; dy++) {
          Point v = {dx, dy};
          Point w = rot(v);

          Point q = add(p, v);
          Point r = add(q, w);
          Point s = add(p, w);

          if (is_tree(grid, q) && is_tree(grid, r) && is_tree(grid, s)) {
            sqr++;
          }
        }
      }
    }
  }
  printf("%d\n", sqr);
  return 0;
}
