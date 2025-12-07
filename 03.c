#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

char buffer[BUFSIZ];

int main(int argc, char *argv[argc]) {
  if (argc < 2)
    return 1;
  FILE *input = fopen(argv[1], "r");
  long total = 0;
  while (fgets(buffer, sizeof(buffer), input)) {
    auto len = strlen(buffer);
    /* int seconds[10] = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1}; */
    size_t index = 0;
    long largest = buffer[0] - '0';
    for (size_t i = 1; i < len - 1; i++) {
      long digit = buffer[i] - '0';
      if (digit > largest) {
        index = i;
        largest = digit;
      }
    }
  }
  return 0;
}
