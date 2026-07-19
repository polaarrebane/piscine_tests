#include "tests.h"

int ft_strlen(char *str);
void ft_putstr(char *str);
void ft_putnbr(int nb);
int ft_atoi(char *str);
void ft_putnbr_base(int nbr, char *base);
int ft_atoi_base(char *str, char *base);

int failed_tests = 0;

int main()
{
    int expected, actual;
    char *test_string = "";

    printf("==========\n" "ft_strlen" "\n\n");

    printf("test 00\n");
    test_string = "Ecole 42";
    printf("ft_strlen(\"%s\")\n", test_string);
    assert_equal_int(strlen(test_string), ft_strlen(test_string));

    printf("test 01\n");
    test_string = "";
    printf("ft_strlen(\"%s\")\n", test_string);
    assert_equal_int(strlen(test_string), ft_strlen(test_string));

    printf("test 02\n");
    test_string = "!@#$%^&*()";
    printf("ft_strlen(\"%s\")\n", test_string);
    assert_equal_int(strlen(test_string), ft_strlen(test_string));

    printf("----------\n\n");


    printf("==========\n" "ft_atoi" "\n\n");

    printf("test 00\n");
    test_string = "0";
    printf("ft_atoi(\"%s\")\n", test_string);
    assert_equal_int(atoi(test_string), ft_atoi(test_string));

    printf("test 01\n");
    test_string = "1";
    printf("ft_atoi(\"%s\")\n", test_string);
    assert_equal_int(atoi(test_string), ft_atoi(test_string));

    printf("test 02\n");
    test_string = "+1";
    printf("ft_atoi(\"%s\")\n", test_string);
    assert_equal_int(atoi(test_string), ft_atoi(test_string));

    printf("test 03\n");
    test_string = "+12";
    printf("ft_atoi(\"%s\")\n", test_string);
    assert_equal_int(atoi(test_string), ft_atoi(test_string));

    printf("test 04\n");
    test_string = "-1";
    printf("ft_atoi(\"%s\")\n", test_string);
    assert_equal_int(atoi(test_string), ft_atoi(test_string));

    printf("test 05\n");
    test_string = "-2147483648ups";
    printf("ft_atoi(\"%s\")\n", test_string);
    assert_equal_int(atoi(test_string), ft_atoi(test_string));

    printf("test 06\n");
    test_string = "2147483647";
    printf("ft_atoi(\"%s\")\n", test_string);
    assert_equal_int(atoi(test_string), ft_atoi(test_string));

    printf("----------\n\n");


    printf("==========\n" "Total: ");
    if(!failed_tests)
        printf(ANSI_COLOR_GREEN "[SUCCESS]\n" ANSI_COLOR_RESET);
    else
        printf(ANSI_COLOR_RED "[KO]\n" ANSI_COLOR_RESET);
    printf("%d failed.\n", failed_tests);
}
