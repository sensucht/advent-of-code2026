#include <stdio.h>
#define INPUT "input.txt"
#define TABLE_SIZE 1000

int main() {
  int frequency[TABLE_SIZE] = {0};
  int number;
  int first = -1;
  int second = -1;
  int third = -1;

  FILE *file = fopen(INPUT, "r");
  if (file == NULL) {
    return 1;
  }

  while (fscanf(file, "%d", &number) == 1) {
    frequency[number]++;
  }

  fclose(file);

  int i;
  for (i = 0; i < TABLE_SIZE; i++) {
    if (frequency[i] == 0) {
      continue;
    }
    if (first == -1 || frequency[i] < frequency[first]) {
      third = second;
      second = first;
      first = i;
    } else if (second == -1 || frequency[i] < frequency[second]) {
      third = second;
      second = i;
    } else if (third == -1 || frequency[i] < frequency[third]) {
      third = i;
    }
  }

  printf("%d %d %d", first, second, third);

  printf("the final result is: %d", first * second * third);

  return 0;
}
