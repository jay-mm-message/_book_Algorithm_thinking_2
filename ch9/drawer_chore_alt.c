#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DRAWERS 300000

int find(int drawer, int parent[]) {
  int set = drawer, temp;
  while (parent[set] != set)
    set = parent[set];
  while (parent[drawer] != set) {
    temp = parent[drawer];
    parent[drawer] = set;
    drawer = temp;
  }
  return set;
}

void union_sets(int drawer1, int drawer2, int parent[], int size[],
                int empty_of[]) {
  int set1, set2, empty, temp;
  set1 = find(drawer1, parent);
  set2 = find(drawer2, parent);

  empty = empty_of[set2];
  if (set1 != set2) {
    if (size[set1] > size[set2]) {
      temp = set1;
      set1 = set2;
      set2 = temp;
    }
    parent[set1] = set2;
    size[set2] = size[set2] + size[set1];
    empty_of[set2] = empty;
  }
  else
    empty_of[set1] = -1;

  printf("LADICA\n");
}

int main(void) {
  static int parent[MAX_DRAWERS + 1], size[MAX_DRAWERS + 1];
  static int empty_of[MAX_DRAWERS + 1];
  int num_items, num_drawers, i;
  int drawer_a, drawer_b;

  scanf("%d%d", &num_items, &num_drawers);
  for (i = 1; i <= num_drawers; i++) {
    parent[i] = i;
    size[i] = 1;
    empty_of[i] = i;
  }

  for (i = 1; i <= num_items; i++) {
    scanf("%d%d", &drawer_a, &drawer_b);

    if (empty_of[find(drawer_a, parent)] == drawer_a)
      union_sets(drawer_a, drawer_b, parent, size, empty_of);

    else if (empty_of[find(drawer_b, parent)] == drawer_b)
      union_sets(drawer_b, drawer_a, parent, size, empty_of);

    else if (empty_of[find(drawer_a, parent)] != -1)
      union_sets(drawer_a, drawer_b, parent, size, empty_of);

    else if (empty_of[find(drawer_b, parent)] != -1)
      union_sets(drawer_b, drawer_a, parent, size, empty_of);

    else
      printf("SMECE\n");
  }
  return 0;
}
