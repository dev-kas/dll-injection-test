#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  printf("Starting solver... Use ^C to exit\n");

  // setup
  srand((unsigned int)time(NULL)); // initialize the rng seed
  int seed_modifier = 10 + rand() % 40;
  for (int i = 0; i < seed_modifier; ++i) {
    rand();
  }

  // the game loop
  for (;;) {
    int number = 10 + rand() % 90;
    printf("The number is %d\n", number);
    getchar();
  }
  return 0;
}
