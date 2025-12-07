#include <stdio.h>
#include <stdlib.h>
/*
 * prime factors
 * 2:	11 22 ... 99 (step 11)
 * 3:	111 222 ... 999 (step 111)
 * 4:	1010 1111 1212 ... 3232 3333 ... 9999 (step 101, also covers step 1111 = 101 * 11)
 * 5:	11111 22222 ... 99999
 * 6:	100100 101101 ... 111111 ... 999999 (step 1001, doesn't cover e.g. 121212)
 *
 * Approximate approach for efficient, correct enumeration: maintain
 * multiple iterators, one for each repeating unit length, and thread
 * their traversals together. Iterate the smallest until it is >=
 * another (or all others?) (or until done if it is the last), and
 * don't count the last iteration if it lands on a common multiple. We
 * only need to handle 2 prime factors: 30 digit decimal numbers are
 * out of scope here.
 *
 * alternative: array of digits thinking, enumerate with backtracking on number of
 *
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
      long range_total = 0;

      for (long step_digits = 1; step_digits <= (id_digits + 1) / 2;
           step_digits++) {
        long step = tensup[step_digits] + 1;
        long start = step * tensup[step_digits - 1];
        long end = step * (tensup[step_digits] - 1);
        if (end < low)
          continue;
        printf("Finding invalids with step %ld in [%ld, %ld]\n", step, start,
               end);
        for (long i = start; i <= end; i += step) {
          if (low <= i && i <= high)
            range_total += i;
        }
      }

      printf("found %ld\n", range_total);
      total += range_total;
    }
  }

  printf("%ld\n", total);

  return 0;
}
