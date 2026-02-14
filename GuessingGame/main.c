#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  printf("Starting game... Use ^C to exit\n");

  // setup
  srand((unsigned int)time(NULL)); // initialize the rng seed
  int seed_modifier = 10 + rand() % 40;
  for (int i = 0; i < seed_modifier; ++i) {
    rand();
  }

  // the game loop
  for (;;) {
    printf("Thinking of a number...\n");
    int number = 10 + rand() % 90;
    printf("Done! Guess the number: ");
    int guess;
    int is_valid_input = scanf_s("%d", &guess);
    if (is_valid_input != 1) {
      printf("Invalid input! Please enter a number.\n");
      int c;
      while ((c = getchar()) != '\n' && c != EOF) {
      }
      continue;
    }

    char *status = "does not match";
    if (number == guess) {
      status = "matches";
    }

    printf("Your guess (%d) %s the number I guessed (%d)\n", guess, status,
           number);
  }
  return 0;
}
