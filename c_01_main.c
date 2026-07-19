#include "tests.h"
#include <limits.h>
#include <unistd.h>
#include <fcntl.h>

void ft_ft(int *nbr);
void ft_ultimate_ft(int *********nbr);
void ft_swap(int *a, int *b);
void ft_div_mod(int a, int b, int *div, int *mod);
void ft_ultimate_div_mod(int *a, int *b);
void ft_putstr(char *str);
int ft_strlen(char *str);
void ft_rev_int_tab(int *tab, int size);
void ft_sort_int_tab(int *tab, int size);

int failed_tests = 0;

/* --- helper: compare two int arrays element by element --- */
static void assert_equal_int_array(int *expected, int *actual, int size)
{
    for (int i = 0; i < size; i++)
    {
        printf("index %d: ", i);
        assert_equal_int(expected[i], actual[i]);
    }
}

/* --- helper: capture stdout produced during a call --- */
static char capture_buf[4096];
static int saved_stdout_fd;
static int capture_tmp_fd;

static void capture_start(void)
{
    fflush(stdout);
    saved_stdout_fd = dup(STDOUT_FILENO);
    capture_tmp_fd = open("/tmp/.ft_c01_capture", O_RDWR | O_CREAT | O_TRUNC, 0600);
    dup2(capture_tmp_fd, STDOUT_FILENO);
}

static char *capture_stop(void)
{
    ssize_t n;

    fflush(stdout);
    dup2(saved_stdout_fd, STDOUT_FILENO);
    close(saved_stdout_fd);
    lseek(capture_tmp_fd, 0, SEEK_SET);
    n = read(capture_tmp_fd, capture_buf, sizeof(capture_buf) - 1);
    capture_buf[n > 0 ? n : 0] = '\0';
    close(capture_tmp_fd);
    return capture_buf;
}

int main()
{
    int n;
    int a, b, d, m;

    printf("==========\n" "ft_ft" "\n\n");

    printf("test 00\n");
    n = 0;
    printf("ft_ft(&n) with n = 0\n");
    ft_ft(&n);
    assert_equal_int(42, n);

    printf("test 01\n");
    n = -1;
    printf("ft_ft(&n) with n = -1\n");
    ft_ft(&n);
    assert_equal_int(42, n);

    printf("test 02\n");
    n = INT_MAX;
    printf("ft_ft(&n) with n = INT_MAX\n");
    ft_ft(&n);
    assert_equal_int(42, n);

    printf("test 03\n");
    n = 42;
    printf("ft_ft(&n) with n = 42 (idempotent)\n");
    ft_ft(&n);
    assert_equal_int(42, n);

    printf("----------\n\n");

    printf("==========\n" "ft_ultimate_ft" "\n\n");

    printf("test 00\n");
    n = 0;
    int *p1 = &n, **p2 = &p1, ***p3 = &p2, ****p4 = &p3,
        *****p5 = &p4, ******p6 = &p5, *******p7 = &p6,
        ********p8 = &p7, *********p9 = &p8;
    printf("ft_ultimate_ft(p9) with n = 0, through 9 levels of pointers\n");
    ft_ultimate_ft(p9);
    assert_equal_int(42, n);

    printf("test 01\n");
    n = -7;
    printf("ft_ultimate_ft(p9) with n = -7\n");
    ft_ultimate_ft(p9);
    assert_equal_int(42, n);

    printf("----------\n\n");

    printf("==========\n" "ft_swap" "\n\n");

    printf("test 00\n");
    a = 1; b = 2;
    printf("ft_swap(&a, &b) with a = 1, b = 2\n");
    ft_swap(&a, &b);
    assert_equal_int(2, a);
    assert_equal_int(1, b);

    printf("test 01\n");
    a = -5; b = -10;
    printf("ft_swap(&a, &b) with a = -5, b = -10\n");
    ft_swap(&a, &b);
    assert_equal_int(-10, a);
    assert_equal_int(-5, b);

    printf("test 02\n");
    a = 0; b = 42;
    printf("ft_swap(&a, &b) with a = 0, b = 42\n");
    ft_swap(&a, &b);
    assert_equal_int(42, a);
    assert_equal_int(0, b);

    printf("test 03\n");
    a = INT_MIN; b = INT_MAX;
    printf("ft_swap(&a, &b) with a = INT_MIN, b = INT_MAX\n");
    ft_swap(&a, &b);
    assert_equal_int(INT_MAX, a);
    assert_equal_int(INT_MIN, b);

    printf("test 04\n");
    a = 55;
    printf("ft_swap(&a, &a) (aliasing, same address) with a = 55\n");
    ft_swap(&a, &a);
    assert_equal_int(55, a);

    printf("----------\n\n");

    printf("==========\n" "ft_div_mod" "\n\n");

    printf("test 00\n");
    printf("ft_div_mod(10, 2, &d, &m) (exact division)\n");
    ft_div_mod(10, 2, &d, &m);
    assert_equal_int(5, d);
    assert_equal_int(0, m);

    printf("test 01\n");
    printf("ft_div_mod(10, 3, &d, &m) (division with remainder)\n");
    ft_div_mod(10, 3, &d, &m);
    assert_equal_int(3, d);
    assert_equal_int(1, m);

    printf("test 02\n");
    printf("ft_div_mod(3, 10, &d, &m) (a < b)\n");
    ft_div_mod(3, 10, &d, &m);
    assert_equal_int(0, d);
    assert_equal_int(3, m);

    printf("test 03\n");
    printf("ft_div_mod(-7, 2, &d, &m) (negative dividend, C99 truncation)\n");
    ft_div_mod(-7, 2, &d, &m);
    assert_equal_int(-3, d);
    assert_equal_int(-1, m);

    printf("test 04\n");
    printf("ft_div_mod(7, -2, &d, &m) (negative divisor)\n");
    ft_div_mod(7, -2, &d, &m);
    assert_equal_int(-3, d);
    assert_equal_int(1, m);

    printf("test 05\n");
    printf("ft_div_mod(-7, -2, &d, &m) (both negative)\n");
    ft_div_mod(-7, -2, &d, &m);
    assert_equal_int(3, d);
    assert_equal_int(-1, m);

    printf("test 06\n");
    printf("ft_div_mod(0, 5, &d, &m) (zero dividend)\n");
    ft_div_mod(0, 5, &d, &m);
    assert_equal_int(0, d);
    assert_equal_int(0, m);

    printf("----------\n\n");

    printf("==========\n" "ft_ultimate_div_mod" "\n\n");

    printf("test 00\n");
    a = 42; b = 19;
    printf("ft_ultimate_div_mod(&a, &b) with a = 42, b = 19\n");
    ft_ultimate_div_mod(&a, &b);
    assert_equal_int(2, a);
    assert_equal_int(4, b);

    printf("test 01\n");
    a = 10; b = 2;
    printf("ft_ultimate_div_mod(&a, &b) with a = 10, b = 2 (exact division)\n");
    ft_ultimate_div_mod(&a, &b);
    assert_equal_int(5, a);
    assert_equal_int(0, b);

    printf("test 02\n");
    a = 3; b = 10;
    printf("ft_ultimate_div_mod(&a, &b) with a = 3, b = 10 (a < b)\n");
    ft_ultimate_div_mod(&a, &b);
    assert_equal_int(0, a);
    assert_equal_int(3, b);

    printf("test 03\n");
    a = -7; b = 2;
    printf("ft_ultimate_div_mod(&a, &b) with a = -7, b = 2 (negative a)\n");
    ft_ultimate_div_mod(&a, &b);
    assert_equal_int(-3, a);
    assert_equal_int(-1, b);

    printf("----------\n\n");

    printf("==========\n" "ft_putstr" "\n\n");

    printf("test 00\n");
    printf("ft_putstr(\"Hello, World!\")\n");
    capture_start();
    ft_putstr("Hello, World!");
    assert_equal_str("Hello, World!", capture_stop());

    printf("test 01\n");
    printf("ft_putstr(\"\") (empty string)\n");
    capture_start();
    ft_putstr("");
    assert_equal_str("", capture_stop());

    printf("test 02\n");
    printf("ft_putstr(\"line1\\nline2\")\n");
    capture_start();
    ft_putstr("line1\nline2");
    assert_equal_str("line1\nline2", capture_stop());

    printf("----------\n\n");

    printf("==========\n" "ft_strlen" "\n\n");

    printf("test 00\n");
    printf("ft_strlen(\"Ecole 42\")\n");
    assert_equal_int(strlen("Ecole 42"), ft_strlen("Ecole 42"));

    printf("test 01\n");
    printf("ft_strlen(\"\")\n");
    assert_equal_int(strlen(""), ft_strlen(""));

    printf("test 02\n");
    printf("ft_strlen(\"!@#$%%^&*()\")\n");
    assert_equal_int(strlen("!@#$%^&*()"), ft_strlen("!@#$%^&*()"));

    printf("----------\n\n");

    printf("==========\n" "ft_rev_int_tab" "\n\n");

    printf("test 00\n");
    int a1[] = {1, 2, 3};
    int e1[] = {3, 2, 1};
    printf("ft_rev_int_tab([1,2,3], 3) (odd length)\n");
    ft_rev_int_tab(a1, 3);
    assert_equal_int_array(e1, a1, 3);

    printf("test 01\n");
    int a2[] = {1, 2, 3, 4};
    int e2[] = {4, 3, 2, 1};
    printf("ft_rev_int_tab([1,2,3,4], 4) (even length)\n");
    ft_rev_int_tab(a2, 4);
    assert_equal_int_array(e2, a2, 4);

    printf("test 02\n");
    int a3[] = {99};
    printf("ft_rev_int_tab([99], 1) (single element)\n");
    ft_rev_int_tab(a3, 1);
    assert_equal_int(99, a3[0]);

    printf("test 03\n");
    int a4[] = {-3, -2, -1};
    int e4[] = {-1, -2, -3};
    printf("ft_rev_int_tab([-3,-2,-1], 3) (negative values)\n");
    ft_rev_int_tab(a4, 3);
    assert_equal_int_array(e4, a4, 3);

    printf("----------\n\n");

    printf("==========\n" "ft_sort_int_tab" "\n\n");

    printf("test 00\n");
    int s1[] = {3, 2, 1};
    int se1[] = {1, 2, 3};
    printf("ft_sort_int_tab([3,2,1], 3) (descending -> ascending)\n");
    ft_sort_int_tab(s1, 3);
    assert_equal_int_array(se1, s1, 3);

    printf("test 01\n");
    int s2[] = {3, 1, 2, 1, 3};
    int se2[] = {1, 1, 2, 3, 3};
    printf("ft_sort_int_tab([3,1,2,1,3], 5) (duplicates)\n");
    ft_sort_int_tab(s2, 5);
    assert_equal_int_array(se2, s2, 5);

    printf("test 02\n");
    int s3[] = {0, -5, 3, -2, 1};
    int se3[] = {-5, -2, 0, 1, 3};
    printf("ft_sort_int_tab([0,-5,3,-2,1], 5) (negative numbers)\n");
    ft_sort_int_tab(s3, 5);
    assert_equal_int_array(se3, s3, 5);

    printf("test 03\n");
    int s4[] = {INT_MAX, 0, -1, INT_MIN};
    int se4[] = {INT_MIN, -1, 0, INT_MAX};
    printf("ft_sort_int_tab([INT_MAX,0,-1,INT_MIN], 4)\n");
    ft_sort_int_tab(s4, 4);
    assert_equal_int_array(se4, s4, 4);

    printf("----------\n\n");


    printf("==========\n" "Total: ");
    if(!failed_tests)
        printf(ANSI_COLOR_GREEN "[SUCCESS]\n" ANSI_COLOR_RESET);
    else
        printf(ANSI_COLOR_RED "[KO]\n" ANSI_COLOR_RESET);
    printf("%d failed.\n", failed_tests);
}
