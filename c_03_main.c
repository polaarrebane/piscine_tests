#include "tests.h"

int ft_strcmp(char *s1, char *s2);
int ft_strncmp(char *s1, char *s2, unsigned int n);
char *ft_strcat(char *dest, char *src);
char *ft_strncat(char *dest, char *src, unsigned int nb);
char *ft_strstr(char *str, char *to_find);
unsigned int ft_strlcat(char *dest, char *src, unsigned int size);

int failed_tests = 0;

int main()
{
    int expected, actual;
    char *test_string1 = "";
    char *test_string2 = "";

    char expected_buffer[1000];
    char actual_buffer[1000];

    printf("==========\n" "ft_strlen" "\n\n");

    printf("test 00\n");
    test_string1 = "abc";
    printf("ft_strcmp(\"%s\", \"%s\")\n", test_string1, test_string2);

    expected = strcmp(test_string1, test_string2);
    actual = ft_strcmp(test_string1, test_string2);
    assert_equal_sign(expected, actual);

    printf("----------\n\n");


    printf("==========\n" "Total: ");
    if(!failed_tests)
        printf(ANSI_COLOR_GREEN "[SUCCESS]\n" ANSI_COLOR_RESET);
    else
        printf(ANSI_COLOR_RED "[KO]\n" ANSI_COLOR_RESET);
    printf("%d failed.\n", failed_tests);
}
