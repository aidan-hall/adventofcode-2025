#include <stdio.h>
#include <stdlib.h>

int main() {
  long dial = 50;
  long password = 0;
  long offset;
  char lr;
  while (2 == scanf("%c%ld\n", &lr, &offset)) {
    if (lr == 'L') {
      offset = -offset;
    }
    long spins = labs(offset / 100);
    long after = dial + (offset % 100);
    long hits = spins;
    if (after == 0 || (dial != 0 && (after < 0 || after > 99)))
      hits += 1;
    dial = after % 100;
    while (dial < 0)
      dial += 100;
    printf("Rotating %c by %ld times (%ld hits) -> dial at %ld\n", lr, offset,
           hits, dial);
    password += hits;
  }
  printf("%ld\n", password);
}
