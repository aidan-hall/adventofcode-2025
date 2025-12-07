#include <stdio.h>

int main(int argc, char *argv[argc]) {
  long dial = 50;
  long password = 0;
  long offset;
  char lr;
  while (!feof(stdin)) {
    scanf("%c%ld\n", &lr, &offset);
    dial += lr == 'L' ? -offset : offset;
    while (dial < 0)
      dial += 100;
    dial %= 100;
    if (dial == 0)
      password++;
    /* printf("Rotating %c by %ld times: dial at %ld\n", lr, offset, dial); */
  }
  printf("%ld\n", password);
}
