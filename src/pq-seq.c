// pq-seq.c - print PQ q-sequences

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_M 0x00000007
#define MAX_Q 0xffffffff

// m counts the q-sequences in a group
// n counts the terms in a q-sequence

void print_group(long long (*generator)(int, int), int painter, int group, bool last) {
  printf("PQ painter %d group %d q-sequences:\n\n", painter, group);

  for (int m = 0; m <= MAX_M; ++m) {
    int n = 0;

    while (true) {
      long long term = generator(m, n);

      if (term > MAX_Q)
        break;

      printf("%s%lld", n++ == 0 ? "[" : ", ", term);
    }

    puts("]");
  }

  if (!last)
    puts("");
}

long long p32_g0_generator(int m, int n) {
  return (1ll << (2 * n + m)) - (1ll << n);
}

long long p40_g2_generator(int m, int n) {
  return (1ll << (2 * n + m)) + (1ll << n);
}

int main(void) {
  print_group(p32_g0_generator, 32, 0, false);
  print_group(p40_g2_generator, 40, 2, true);
}
