#include <stdio.h>
#include <stdlib.h>
/*
  11 tts: 11 22 33 44 55 66 77 88 99 : 1 digit repeated -> 9 possible
  101 tts: 1010 1111 1212 1313 1414 1515 ... 9898 9999 : 2 digits repeated -> 90
  possible 1001 tts: 100100 101101 ... 998998 999999 : 3 digits repeated -> 900
  possible
 */
long ndigits(long n) {
  long ndigits = 1;
  long m = 10;
  while (m < n) {
    m *= 10;
    ndigits++;
  }
  return ndigits;
}

#define MAX(A, B) (((A) > (B)) ? (A) : (B))
long tensup[] = {1L,
                 10L,
                 100L,
                 1000L,
                 10000L,
                 100000L,
                 1000000L,
                 10000000L,
                 100000000L,
                 1000000000L,
                 10000000000L,
                 100000000000L,
                 1000000000000L,
                 10000000000000L,
                 100000000000000L,
                 1000000000000000L,
                 10000000000000000L,
                 100000000000000000L,
                 1000000000000000000L};
int main(int argc, char *argv[argc]) {
  if (argc < 2)
    return 1;
  FILE *input = fopen(argv[1], "r");

  long low, high;
  long total = 0;
  while (2 == fscanf(input, "%ld-%ld", &low, &high)) {
    getc(input); // consume comma
    long low_digits = ndigits(low);
    long high_digits = ndigits(high);
    printf("low: %ld has %ld digits, high: %ld has %ld digits\n", low,
           low_digits, high, high_digits);
    for (long id_digits = low_digits; id_digits <= high_digits;
         id_digits += 1) {
      // Only check IDs with an even number of digits
      if (id_digits % 2 == 1)
        continue;

      long step_digits = (id_digits + 1) / 2;
      long step = tensup[step_digits] + 1;
      long start = step * tensup[step_digits - 1];
      long end = step * (tensup[step_digits] - 1);
      printf("Finding invalids with step %ld in [%ld, %ld]\n", step, start,
             end);
      long range_total = 0;
      for (long i = start; i <= end; i += step) {
        if (low <= i && i <= high)
          range_total += i;
      }
      total += range_total;
      printf("found %ld\n", range_total);
    }
  }

  printf("%ld\n", total);

  return 0;
}
