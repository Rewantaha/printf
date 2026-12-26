#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <limits.h>
#include "../printf.h"

#define CAP_PATH "/tmp/_printf_test_capture"

typedef struct result
{
	char out[4096];
	int ret;
} result_t;

static int passed;
static int failed;
static int saved_fd = -1;
static int cap_fd = -1;

/* redirect fd 1 to a file so _printf output can be compared */
static void cap_begin(void)
{
	fflush(stdout);
	cap_fd = open(CAP_PATH, O_CREAT | O_TRUNC | O_RDWR, 0600);
	saved_fd = dup(1);
	if (cap_fd < 0 || saved_fd < 0 || dup2(cap_fd, 1) < 0)
	{
		fprintf(stderr, "capture setup failed\n");
		exit(2);
	}
}

static void cap_end(result_t *r)
{
	ssize_t n;

	dup2(saved_fd, 1);
	close(saved_fd);
	lseek(cap_fd, 0, SEEK_SET);
	n = read(cap_fd, r->out, sizeof(r->out) - 1);
	if (n < 0)
		n = 0;
	r->out[n] = '\0';
	close(cap_fd);
}

static void record(int line, const char *fmt, const char *expected,
		int expected_ret, result_t *got)
{
	if (strcmp(expected, got->out) == 0 && expected_ret == got->ret)
	{
		passed++;
		return;
	}
	failed++;
	printf("FAIL line %d  format \"%s\"\n", line, fmt);
	printf("  expected [%s] (%d chars)\n", expected, expected_ret);
	printf("  got      [%s] (%d chars)\n", got->out, got->ret);
}

#define CHECK_INT(line, fmt, v) do { \
	char exp_[4096]; int exp_ret_; result_t got_; \
	exp_ret_ = snprintf(exp_, sizeof(exp_), fmt, v); \
	cap_begin(); got_.ret = _printf(fmt, v); cap_end(&got_); \
	record(line, fmt, exp_, exp_ret_, &got_); \
} while (0)

#define CHECK_UINT(line, fmt, v) do { \
	char exp_[4096]; int exp_ret_; result_t got_; \
	exp_ret_ = snprintf(exp_, sizeof(exp_), fmt, v); \
	cap_begin(); got_.ret = _printf(fmt, v); cap_end(&got_); \
	record(line, fmt, exp_, exp_ret_, &got_); \
} while (0)

#define CHECK_STR(line, fmt, v) do { \
	char exp_[4096]; int exp_ret_; result_t got_; \
	exp_ret_ = snprintf(exp_, sizeof(exp_), fmt, v); \
	cap_begin(); got_.ret = _printf(fmt, v); cap_end(&got_); \
	record(line, fmt, exp_, exp_ret_, &got_); \
} while (0)

#define CHECK_CHAR(line, fmt, v) do { \
	char exp_[4096]; int exp_ret_; result_t got_; \
	exp_ret_ = snprintf(exp_, sizeof(exp_), fmt, v); \
	cap_begin(); got_.ret = _printf(fmt, v); cap_end(&got_); \
	record(line, fmt, exp_, exp_ret_, &got_); \
} while (0)

#define CHECK_PTR(line, fmt, v) do { \
	char exp_[4096]; int exp_ret_; result_t got_; \
	exp_ret_ = snprintf(exp_, sizeof(exp_), fmt, v); \
	cap_begin(); got_.ret = _printf(fmt, v); cap_end(&got_); \
	record(line, fmt, exp_, exp_ret_, &got_); \
} while (0)

#define CHECK_W_INT(line, fmt, w, v) do { \
	char exp_[4096]; int exp_ret_; result_t got_; \
	exp_ret_ = snprintf(exp_, sizeof(exp_), fmt, w, v); \
	cap_begin(); got_.ret = _printf(fmt, w, v); cap_end(&got_); \
	record(line, fmt, exp_, exp_ret_, &got_); \
} while (0)

#define CHECK_LIT(line, fmt, v, expected) do { \
	result_t got_; \
	cap_begin(); got_.ret = _printf(fmt, v); cap_end(&got_); \
	record(line, fmt, expected, (int)strlen(expected), &got_); \
} while (0)

#define CHECK_PLAIN(line, fmt, expected) do { \
	result_t got_; \
	cap_begin(); got_.ret = _printf(fmt); cap_end(&got_); \
	record(line, fmt, expected, (int)strlen(expected), &got_); \
} while (0)


/* systematic sweep: every format in the list against every value, compared
   with the C library's own snprintf */
static void sweep_int(void)
{
	static const char *fmts[] = {
		"%d", "%i", "%+d", "% d", "%5d", "%-5d", "%05d", "%+05d",
		"%.0d", "%.3d", "%8.3d", "%-8.3d", "%.5d", "%1d", "%12.4d",
		"%+.3d", "% 8d", "%08d", "%+ d", "%-+7d|", "%.0d|"
	};
	static const int values[] = {0, 1, -1, 42, -42, 255, -255,
		INT_MAX, INT_MIN};
	unsigned int i, j;

	for (i = 0; i < sizeof(fmts) / sizeof(fmts[0]); i++)
		for (j = 0; j < sizeof(values) / sizeof(values[0]); j++)
			CHECK_INT(__LINE__, fmts[i], values[j]);
}

static void sweep_uint(void)
{
	static const char *fmts[] = {
		"%u", "%5u", "%-5u", "%05u", "%.3u", "%8.3u", "%o", "%#o",
		"%5o", "%#5o", "%05o", "%#05o", "%.3o", "%#.3o", "%x", "%#x",
		"%5x", "%#5x", "%#08x", "%.4x", "%#.4x", "%X", "%#X", "%#010X"
	};
	static const unsigned int values[] = {0u, 1u, 8u, 42u, 255u, 4096u,
		UINT_MAX};
	unsigned int i, j;

	for (i = 0; i < sizeof(fmts) / sizeof(fmts[0]); i++)
		for (j = 0; j < sizeof(values) / sizeof(values[0]); j++)
			CHECK_UINT(__LINE__, fmts[i], values[j]);
}

static void sweep_str(void)
{
	static const char *fmts[] = {
		"%s", "%5s", "%-5s", "%.2s", "%8.2s", "%.0s", "%.10s", "%12.3s|"
	};
	static const char *values[] = {"", "a", "hello", "a longer string"};
	unsigned int i, j;

	for (i = 0; i < sizeof(fmts) / sizeof(fmts[0]); i++)
		for (j = 0; j < sizeof(values) / sizeof(values[0]); j++)
			CHECK_STR(__LINE__, fmts[i], values[j]);
}

static void sweep_char_ptr(void)
{
	static const char *cfmts[] = {"%c", "%5c", "%-5c", "%3c|"};
	static const int cvals[] = {'A', 'z', '0', 32};
	static const char *pfmts[] = {"%p", "%20p", "%-20p"};
	static void *const pvals[] = {NULL, (void *)0x1, (void *)0xdeadbeef};
	unsigned int i, j;

	for (i = 0; i < sizeof(cfmts) / sizeof(cfmts[0]); i++)
		for (j = 0; j < sizeof(cvals) / sizeof(cvals[0]); j++)
			CHECK_CHAR(__LINE__, cfmts[i], cvals[j]);
	for (i = 0; i < sizeof(pfmts) / sizeof(pfmts[0]); i++)
		for (j = 0; j < sizeof(pvals) / sizeof(pvals[0]); j++)
			CHECK_PTR(__LINE__, pfmts[i], pvals[j]);
}

int main(void)
{
	/* %d and %i, plain and with flags, width and precision */
	CHECK_INT(__LINE__, "%d", 0);
	CHECK_INT(__LINE__, "%d", 42);
	CHECK_INT(__LINE__, "%d", -42);
	CHECK_INT(__LINE__, "%i", 7);
	CHECK_INT(__LINE__, "%i", -7);
	CHECK_INT(__LINE__, "%d", INT_MAX);
	CHECK_INT(__LINE__, "%d", INT_MIN);
	CHECK_INT(__LINE__, "%+d", 42);
	CHECK_INT(__LINE__, "%+d", -42);
	CHECK_INT(__LINE__, "%+d", 0);
	CHECK_INT(__LINE__, "% d", 42);
	CHECK_INT(__LINE__, "% d", -42);
	CHECK_INT(__LINE__, "%5d", 42);
	CHECK_INT(__LINE__, "%5d", -42);
	CHECK_INT(__LINE__, "%-5d|", 42);
	CHECK_INT(__LINE__, "%-5d|", -42);
	CHECK_INT(__LINE__, "%05d", 42);
	CHECK_INT(__LINE__, "%05d", -42);
	CHECK_INT(__LINE__, "%+05d", 42);
	CHECK_INT(__LINE__, "% 05d", 42);
	CHECK_INT(__LINE__, "%.3d", 7);
	CHECK_INT(__LINE__, "%.0d", 0);
	CHECK_INT(__LINE__, "%.0d", 5);
	CHECK_INT(__LINE__, "%8.3d|", -5);
	CHECK_INT(__LINE__, "%-8.3d|", -5);
	CHECK_INT(__LINE__, "%1d", 12345);
	CHECK_W_INT(__LINE__, "%*d", 6, 42);
	CHECK_W_INT(__LINE__, "%*d", -6, 42);
	CHECK_W_INT(__LINE__, "%.*d", 4, 42);

	/* %u, %o, %x, %X */
	CHECK_UINT(__LINE__, "%u", 0u);
	CHECK_UINT(__LINE__, "%u", 42u);
	CHECK_UINT(__LINE__, "%u", UINT_MAX);
	CHECK_UINT(__LINE__, "%10u", 42u);
	CHECK_UINT(__LINE__, "%-10u|", 42u);
	CHECK_UINT(__LINE__, "%010u", 42u);
	CHECK_UINT(__LINE__, "%.5u", 42u);
	CHECK_UINT(__LINE__, "%o", 0u);
	CHECK_UINT(__LINE__, "%o", 8u);
	CHECK_UINT(__LINE__, "%#o", 8u);
	CHECK_UINT(__LINE__, "%#o", 0u);
	CHECK_UINT(__LINE__, "%#.0o", 0u);
	CHECK_UINT(__LINE__, "%o", UINT_MAX);
	CHECK_UINT(__LINE__, "%x", 0u);
	CHECK_UINT(__LINE__, "%x", 255u);
	CHECK_UINT(__LINE__, "%x", 3735928559u);
	CHECK_UINT(__LINE__, "%X", 3735928559u);
	CHECK_UINT(__LINE__, "%#x", 255u);
	CHECK_UINT(__LINE__, "%#X", 255u);
	CHECK_UINT(__LINE__, "%#x", 0u);
	CHECK_UINT(__LINE__, "%#010x", 255u);
	CHECK_UINT(__LINE__, "%10.4x|", 255u);
	CHECK_UINT(__LINE__, "%-10.4x|", 255u);
	CHECK_UINT(__LINE__, "%.0x", 0u);

	/* %c */
	CHECK_CHAR(__LINE__, "%c", 'A');
	CHECK_CHAR(__LINE__, "%5c|", 'A');
	CHECK_CHAR(__LINE__, "%-5c|", 'A');
	CHECK_CHAR(__LINE__, "%c", 0);

	/* %s */
	CHECK_STR(__LINE__, "%s", "hello");
	CHECK_STR(__LINE__, "%s", "");
	CHECK_STR(__LINE__, "%10s|", "hi");
	CHECK_STR(__LINE__, "%-10s|", "hi");
	CHECK_STR(__LINE__, "%.2s", "hello");
	CHECK_STR(__LINE__, "%8.2s|", "hello");
	CHECK_STR(__LINE__, "%.0s|", "hello");
	CHECK_STR(__LINE__, "%s", "a string with spaces");

	/* %p */
	CHECK_PTR(__LINE__, "%p", NULL);
	CHECK_PTR(__LINE__, "%p", (void *)0x1234);
	CHECK_PTR(__LINE__, "%20p", (void *)0x1234);
	CHECK_PTR(__LINE__, "%p", (void *)0x7ffd5e6a3b40);

	/* %% and mixed text */
	CHECK_PLAIN(__LINE__, "%%", "%");
	CHECK_PLAIN(__LINE__, "100%% done", "100% done");
	CHECK_PLAIN(__LINE__, "%5%|", "    %|");
	CHECK_PLAIN(__LINE__, "%-5%|", "%    |");
	CHECK_PLAIN(__LINE__, "no conversions here", "no conversions here");
	CHECK_PLAIN(__LINE__, "", "");

	/* %b, binary, compared with hand written expectations */
	CHECK_LIT(__LINE__, "%b", 0u, "0");
	CHECK_LIT(__LINE__, "%b", 1u, "1");
	CHECK_LIT(__LINE__, "%b", 5u, "101");
	CHECK_LIT(__LINE__, "%b", 255u,
		"11111111");
	CHECK_LIT(__LINE__, "%10b|", 5u, "       101|");
	CHECK_LIT(__LINE__, "%-10b|", 5u, "101       |");
	CHECK_LIT(__LINE__, "%#b", 5u, "0b101");
	CHECK_LIT(__LINE__, "%#010b|", 5u, "0b00000101|");
	CHECK_LIT(__LINE__, "%.8b", 5u, "00000101");

	/* %S, non printable characters become \xHH */
	CHECK_LIT(__LINE__, "%S", "plain", "plain");
	CHECK_LIT(__LINE__, "%S", "a\nb", "a\\x0Ab");
	CHECK_LIT(__LINE__, "%S", "\x01\x7f", "\\x01\\x7F");
	CHECK_LIT(__LINE__, "%S", "tab\there", "tab\\x09here");

	/* %r reverse, %R rot13 */
	CHECK_LIT(__LINE__, "%r", "abc", "cba");
	CHECK_LIT(__LINE__, "%r", "", "");
	CHECK_LIT(__LINE__, "%r", "hello world", "dlrow olleh");
	CHECK_LIT(__LINE__, "%R", "abc", "nop");
	CHECK_LIT(__LINE__, "%R", "Hello, World!", "Uryyb, Jbeyq!");
	CHECK_LIT(__LINE__, "%R", "123", "123");

	/* error cases */
	{
		result_t got;

		cap_begin();
		got.ret = _printf(NULL);
		cap_end(&got);
		if (got.ret == -1)
			passed++;
		else
		{
			failed++;
			printf("FAIL _printf(NULL) returned %d\n", got.ret);
		}
		cap_begin();
		got.ret = _printf("abc%");
		cap_end(&got);
		if (got.ret == -1 && strcmp(got.out, "abc") == 0)
			passed++;
		else
		{
			failed++;
			printf("FAIL trailing %% returned %d, output [%s]\n",
			       got.ret, got.out);
		}
		cap_begin();
		got.ret = _printf("%ld", 5L);
		cap_end(&got);
		if (got.ret == -1)
			passed++;
		else
		{
			failed++;
			printf("FAIL %%ld returned %d\n", got.ret);
		}
	}

	sweep_int();
	sweep_uint();
	sweep_str();
	sweep_char_ptr();

	printf("\n%d passed, %d failed\n", passed, failed);
	return (failed == 0 ? 0 : 1);
}
