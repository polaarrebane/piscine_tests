#include "tests.h"

void assert_equal_int(int expected, int actual) {
  printf("expected: %d\n", expected);
  printf("actual: %d\n", actual);
  if (expected == actual)
    printf(ANSI_COLOR_GREEN "[PASS]\n" ANSI_COLOR_RESET);
  else {
    printf(ANSI_COLOR_RED "[FAIL]\n" ANSI_COLOR_RESET);
    failed_tests++;
  }
  printf("\n");
}

void assert_equal_str(const char *expected, const char *actual) {
  printf("expected: %s\n", expected);
  printf("actual: %s\n", actual);
  if (strcmp(expected, actual) == 0)
    printf(ANSI_COLOR_GREEN "[PASS]\n" ANSI_COLOR_RESET);
  else {
    printf(ANSI_COLOR_RED "[FAIL]\n" ANSI_COLOR_RESET);
    failed_tests++;
  }
  printf("\n");
}

void assert_equal_ptr(const void *expected, const void *actual) {
  printf("expected: %p\n", expected);
  printf("actual: %p\n", actual);
  if (expected == actual)
    printf(ANSI_COLOR_GREEN "[PASS]\n" ANSI_COLOR_RESET);
  else {
    printf(ANSI_COLOR_RED "[FAIL]\n" ANSI_COLOR_RESET);
    failed_tests++;
  }
  printf("\n");
}

void assert_equal_char_array(const char *expected, const char *actual,
                             size_t size) {
  printf("expected: ");
  for (size_t i = 0; i < size; i++)
    printf("%c", expected[i]);
  printf("\n");
  printf("actual: ");
  for (size_t i = 0; i < size; i++)
    printf("%c", actual[i]);
  printf("\n");
  if (memcmp(expected, actual, size) == 0)
    printf(ANSI_COLOR_GREEN "[PASS]\n" ANSI_COLOR_RESET);
  else {
    printf(ANSI_COLOR_RED "[FAIL]\n" ANSI_COLOR_RESET);
    failed_tests++;
  }
  printf("\n");
}

void assert_equal_sign(int expected, int actual) {
  int expected_sign = (expected > 0) - (expected < 0);
  int actual_sign = (actual > 0) - (actual < 0);
  printf("expected: %d\n", expected);
  printf("actual: %d\n", actual);
  if (expected_sign == actual_sign)
    printf(ANSI_COLOR_GREEN "[PASS]\n" ANSI_COLOR_RESET);
  else {
    printf(ANSI_COLOR_RED "[FAIL]\n" ANSI_COLOR_RESET);
    failed_tests++;
  }
  printf("\n");
}
