int main(void) {
  int counter = 0;
  int odd_count = 0;
  int even_count = 0;

  while (counter < 21) {
    ++counter;
    if ((counter & 1) != 0) {
      ++odd_count;
    } else {
      ++even_count;
    }
  }
  return 0;
}