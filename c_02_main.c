#include "tests.h"
#include <unistd.h>
#include <fcntl.h>

char *ft_strcpy(char *dest, char *src);
char *ft_strncpy(char *dest, char *src, unsigned int n);
int ft_str_is_alpha(char *str);
int ft_str_is_numeric(char *str);
int ft_str_is_lowercase(char *str);
int ft_str_is_uppercase(char *str);
int ft_str_is_printable(char *str);
char *ft_strupcase(char *str);
char *ft_strlowcase(char *str);
char *ft_strcapitalize(char *str);
unsigned int ft_strlcpy(char *dest, char *src, unsigned int size);
void ft_putstr_non_printable(char *str);
void *ft_print_memory(void *addr, unsigned int size);

int failed_tests = 0;

/* --- helper: capture stdout produced during a call --- */
static char capture_buf[4096];
static int saved_stdout_fd;
static int capture_tmp_fd;

static void capture_start(void)
{
    fflush(stdout);
    saved_stdout_fd = dup(STDOUT_FILENO);
    capture_tmp_fd = open("/tmp/.ft_c02_capture", O_RDWR | O_CREAT | O_TRUNC, 0600);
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
    char dest[64];
    char *ret;

    printf("==========\n" "ft_strcpy" "\n\n");

    printf("test 00\n");
    printf("ft_strcpy(dest, \"shrek\") (return value is dest)\n");
    ret = ft_strcpy(dest, "shrek");
    assert_equal_ptr(dest, ret);
    assert_equal_str("shrek", dest);

    printf("test 01\n");
    printf("ft_strcpy(dest, \"\") (empty src)\n");
    ft_strcpy(dest, "");
    assert_equal_str("", dest);

    printf("test 02\n");
    printf("ft_strcpy(dest, \"Hello, World! 42 #C\") (special chars)\n");
    ft_strcpy(dest, "Hello, World! 42 #C");
    assert_equal_str("Hello, World! 42 #C", dest);

    printf("----------\n\n");

    printf("==========\n" "ft_strncpy" "\n\n");

    printf("test 00\n");
    memset(dest, 0x7E, sizeof(dest));
    printf("ft_strncpy(dest, \"hey\", 16) (n > strlen(src), pads with NUL)\n");
    ft_strncpy(dest, "hey", 16);
    assert_equal_char_array("hey\0\0\0\0\0\0\0\0\0\0\0\0\0", dest, 16);

    printf("test 01\n");
    memset(dest, 0x2A, sizeof(dest));
    printf("ft_strncpy(dest, \"Shrek\", 5) (n == strlen(src), no terminator)\n");
    ft_strncpy(dest, "Shrek", 5);
    assert_equal_char_array("Shrek", dest, 5);

    printf("test 02\n");
    memset(dest, 0x33, sizeof(dest));
    printf("ft_strncpy(dest, \"Morshu\", 3) (n < strlen(src), truncates)\n");
    ft_strncpy(dest, "Morshu", 3);
    assert_equal_char_array("Mor", dest, 3);

    printf("----------\n\n");

    printf("==========\n" "ft_str_is_alpha" "\n\n");

    printf("test 00\n");
    printf("ft_str_is_alpha(\"\") (empty string)\n");
    assert_equal_int(1, ft_str_is_alpha(""));

    printf("test 01\n");
    printf("ft_str_is_alpha(\"HelloWorld\") (letters only)\n");
    assert_equal_int(1, ft_str_is_alpha("HelloWorld"));

    printf("test 02\n");
    printf("ft_str_is_alpha(\"1abc\") (invalid char at start)\n");
    assert_equal_int(0, ft_str_is_alpha("1abc"));

    printf("test 03\n");
    printf("ft_str_is_alpha(\"abc1\") (invalid char at end)\n");
    assert_equal_int(0, ft_str_is_alpha("abc1"));

    printf("test 04\n");
    printf("ft_str_is_alpha(\"hello world\") (embedded space)\n");
    assert_equal_int(0, ft_str_is_alpha("hello world"));

    printf("----------\n\n");

    printf("==========\n" "ft_str_is_numeric" "\n\n");

    printf("test 00\n");
    printf("ft_str_is_numeric(\"\") (empty string)\n");
    assert_equal_int(1, ft_str_is_numeric(""));

    printf("test 01\n");
    printf("ft_str_is_numeric(\"0123456789\") (all digits)\n");
    assert_equal_int(1, ft_str_is_numeric("0123456789"));

    printf("test 02\n");
    printf("ft_str_is_numeric(\"A123\") (letter at start)\n");
    assert_equal_int(0, ft_str_is_numeric("A123"));

    printf("test 03\n");
    printf("ft_str_is_numeric(\"-42\") (leading minus is not a digit)\n");
    assert_equal_int(0, ft_str_is_numeric("-42"));

    printf("test 04\n");
    printf("ft_str_is_numeric(\"4.2\") (decimal point is not a digit)\n");
    assert_equal_int(0, ft_str_is_numeric("4.2"));

    printf("----------\n\n");

    printf("==========\n" "ft_str_is_lowercase" "\n\n");

    printf("test 00\n");
    printf("ft_str_is_lowercase(\"\") (empty string)\n");
    assert_equal_int(1, ft_str_is_lowercase(""));

    printf("test 01\n");
    printf("ft_str_is_lowercase(\"hello\") (lowercase word)\n");
    assert_equal_int(1, ft_str_is_lowercase("hello"));

    printf("test 02\n");
    printf("ft_str_is_lowercase(\"aBc\") (uppercase in middle)\n");
    assert_equal_int(0, ft_str_is_lowercase("aBc"));

    printf("test 03\n");
    printf("ft_str_is_lowercase(\"abc1\") (digit after lowercase)\n");
    assert_equal_int(0, ft_str_is_lowercase("abc1"));

    printf("----------\n\n");

    printf("==========\n" "ft_str_is_uppercase" "\n\n");

    printf("test 00\n");
    printf("ft_str_is_uppercase(\"\") (empty string)\n");
    assert_equal_int(1, ft_str_is_uppercase(""));

    printf("test 01\n");
    printf("ft_str_is_uppercase(\"HELLO\") (uppercase word)\n");
    assert_equal_int(1, ft_str_is_uppercase("HELLO"));

    printf("test 02\n");
    printf("ft_str_is_uppercase(\"AbC\") (lowercase in middle)\n");
    assert_equal_int(0, ft_str_is_uppercase("AbC"));

    printf("test 03\n");
    printf("ft_str_is_uppercase(\"ABC1\") (digit after uppercase)\n");
    assert_equal_int(0, ft_str_is_uppercase("ABC1"));

    printf("----------\n\n");

    printf("==========\n" "ft_str_is_printable" "\n\n");

    printf("test 00\n");
    printf("ft_str_is_printable(\"\") (empty string)\n");
    assert_equal_int(1, ft_str_is_printable(""));

    printf("test 01\n");
    printf("ft_str_is_printable(\"Hello, World! 42\") (ordinary sentence)\n");
    assert_equal_int(1, ft_str_is_printable("Hello, World! 42"));

    printf("test 02\n");
    printf("ft_str_is_printable(\"abc\\n\") (trailing newline)\n");
    assert_equal_int(0, ft_str_is_printable("abc\n"));

    printf("test 03\n");
    printf("ft_str_is_printable(\"\\tabc\") (leading tab)\n");
    assert_equal_int(0, ft_str_is_printable("\tabc"));

    printf("----------\n\n");

    printf("==========\n" "ft_strupcase" "\n\n");

    printf("test 00\n");
    strcpy(dest, "abcdefghijklmnopqrstuvwxyz");
    printf("ft_strupcase(dest) with dest = full lowercase alphabet\n");
    ret = ft_strupcase(dest);
    assert_equal_ptr(dest, ret);
    assert_equal_str("ABCDEFGHIJKLMNOPQRSTUVWXYZ", dest);

    printf("test 01\n");
    strcpy(dest, "HeLLo WoRLd 42!");
    printf("ft_strupcase(dest) with dest = \"HeLLo WoRLd 42!\" (mixed content)\n");
    ft_strupcase(dest);
    assert_equal_str("HELLO WORLD 42!", dest);

    printf("test 02\n");
    strcpy(dest, "");
    printf("ft_strupcase(dest) with dest = \"\" (empty string)\n");
    ft_strupcase(dest);
    assert_equal_str("", dest);

    printf("----------\n\n");

    printf("==========\n" "ft_strlowcase" "\n\n");

    printf("test 00\n");
    strcpy(dest, "ABCDEFGHIJKLMNOPQRSTUVWXYZ");
    printf("ft_strlowcase(dest) with dest = full uppercase alphabet\n");
    ret = ft_strlowcase(dest);
    assert_equal_ptr(dest, ret);
    assert_equal_str("abcdefghijklmnopqrstuvwxyz", dest);

    printf("test 01\n");
    strcpy(dest, "HeLLo WoRLd 42!");
    printf("ft_strlowcase(dest) with dest = \"HeLLo WoRLd 42!\" (mixed content)\n");
    ft_strlowcase(dest);
    assert_equal_str("hello world 42!", dest);

    printf("test 02\n");
    strcpy(dest, "");
    printf("ft_strlowcase(dest) with dest = \"\" (empty string)\n");
    ft_strlowcase(dest);
    assert_equal_str("", dest);

    printf("----------\n\n");

    printf("==========\n" "ft_strcapitalize" "\n\n");

    printf("test 00\n");
    strcpy(dest, "hi, how are you? 42words forty-two; fifty+and+one");
    printf("ft_strcapitalize(dest) (subject example)\n");
    ret = ft_strcapitalize(dest);
    assert_equal_ptr(dest, ret);
    assert_equal_str("Hi, How Are You? 42words Forty-Two; Fifty+And+One", dest);

    printf("test 01\n");
    strcpy(dest, "");
    printf("ft_strcapitalize(dest) with dest = \"\" (empty string)\n");
    ft_strcapitalize(dest);
    assert_equal_str("", dest);

    printf("test 02\n");
    strcpy(dest, "HELLO GUYS");
    printf("ft_strcapitalize(dest) with dest = \"HELLO GUYS\" (all-uppercase normalized)\n");
    ft_strcapitalize(dest);
    assert_equal_str("Hello Guys", dest);

    printf("test 03\n");
    strcpy(dest, "4cats");
    printf("ft_strcapitalize(dest) with dest = \"4cats\" (word starts with digit)\n");
    ft_strcapitalize(dest);
    assert_equal_str("4cats", dest);

    printf("test 04\n");
    strcpy(dest, "foo_bar");
    printf("ft_strcapitalize(dest) with dest = \"foo_bar\" (underscore is a separator)\n");
    ft_strcapitalize(dest);
    assert_equal_str("Foo_Bar", dest);

    printf("----------\n\n");

    printf("==========\n" "ft_strlcpy" "\n\n");

    printf("test 00\n");
    memset(dest, 0x03, sizeof(dest));
    printf("ft_strlcpy(dest, \"Shrek\", sizeof(dest)) (ample buffer)\n");
    assert_equal_int(5, (int)ft_strlcpy(dest, "Shrek", sizeof(dest)));
    assert_equal_char_array("Shrek", dest, 6);

    printf("test 01\n");
    memset(dest, 0x03, sizeof(dest));
    printf("ft_strlcpy(dest, \"pseudopseudohypoparathyroidism\", 7) (truncation)\n");
    assert_equal_int(30, (int)ft_strlcpy(dest, "pseudopseudohypoparathyroidism", 7));
    assert_equal_char_array("pseudo", dest, 7);

    printf("test 02\n");
    memset(dest, 0x03, sizeof(dest));
    printf("ft_strlcpy(dest, \"xDD\", 0) (size == 0, dest untouched)\n");
    assert_equal_int(3, (int)ft_strlcpy(dest, "xDD", 0));
    assert_equal_int(0x03, (unsigned char)dest[0]);

    printf("----------\n\n");

    printf("==========\n" "ft_putstr_non_printable" "\n\n");

    printf("test 00\n");
    printf("ft_putstr_non_printable(\"Hello\\nHow are you?\") (subject example)\n");
    capture_start();
    ft_putstr_non_printable("Hello\nHow are you?");
    assert_equal_str("Hello\\0aHow are you?", capture_stop());

    printf("test 01\n");
    printf("ft_putstr_non_printable(\"Hello, World! 123\") (fully printable)\n");
    capture_start();
    ft_putstr_non_printable("Hello, World! 123");
    assert_equal_str("Hello, World! 123", capture_stop());

    printf("test 02\n");
    char in3[2] = {(char)0xAB, 0};
    printf("ft_putstr_non_printable with byte 0xAB (lowercase hex escape)\n");
    capture_start();
    ft_putstr_non_printable(in3);
    assert_equal_str("\\ab", capture_stop());

    printf("test 03\n");
    char in4[6] = {'A', '\t', 'B', '\n', 'C', 0};
    printf("ft_putstr_non_printable with alternating printable/non-printable bytes\n");
    capture_start();
    ft_putstr_non_printable(in4);
    assert_equal_str("A\\09B\\0aC", capture_stop());

    printf("----------\n\n");

    printf("==========\n" "ft_print_memory" "\n\n");

    printf("test 00\n");
    int x = 42;
    printf("ft_print_memory(&x, sizeof(x)) (return value is the address passed in)\n");
    capture_start();
    void *pm_ret = ft_print_memory(&x, sizeof(x));
    capture_stop();
    assert_equal_ptr(&x, pm_ret);

    printf("test 01\n");
    unsigned char data[2] = {'A', 'B'};
    printf("ft_print_memory(data, 2) (hex dump contains bytes 4142 and text AB)\n");
    capture_start();
    ft_print_memory(data, 2);
    char *out = capture_stop();
    int found = (strstr(out, "4142") != NULL && strstr(out, "AB") != NULL);
    assert_equal_int(1, found);

    printf("----------\n\n");


    printf("==========\n" "Total: ");
    if(!failed_tests)
        printf(ANSI_COLOR_GREEN "[SUCCESS]\n" ANSI_COLOR_RESET);
    else
        printf(ANSI_COLOR_RED "[KO]\n" ANSI_COLOR_RESET);
    printf("%d failed.\n", failed_tests);
}
