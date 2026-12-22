#include <stdio.h>

int sample_init(void);
int retX(int x);

int main(void) {
  if (sample_init() != 0) {
    fprintf(stderr, "sample_init failed\n");
    return 1;
  }
  int value = retX(9);
  if (value != 10) {
    fprintf(stderr, "retX(9) = %d, expected 10\n", value);
    return 1;
  }
  puts("gotcha consumer ok");
  return 0;
}
