#ifndef __TESTS__
#define __TESTS__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ANSI_COLOR_RED "\033[31m"
#define ANSI_COLOR_GREEN "\033[32m"
#define ANSI_COLOR_RESET "\033[0m"

void assert_equal_int(int expected, int actual);
void assert_equal_sign(int expected, int actual);
void assert_equal_str(const char *expected, const char *actual);
void assert_equal_ptr(const void *expected, const void *actual);
void assert_equal_char_array(const char *expected, const char *actual,
                             size_t size);

extern int failed_tests;

#endif
