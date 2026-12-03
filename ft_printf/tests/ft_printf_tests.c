#include "ft_printf.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define OUTPUT_CAPACITY 4096

typedef struct s_capture
{
	unsigned char	output[OUTPUT_CAPACITY];
	size_t			length;
	int				return_value;
	int				error;
}t_capture;

static int	g_tests_run;
static int	g_tests_passed;
static int	g_use_color;

static const char	*color(const char *code)
{
	if (g_use_color)
		return (code);
	return ("");
}

static int	capture_begin(FILE **stream, int *saved_stdout)
{
	fflush(stdout);
	*stream = tmpfile();
	if (*stream == NULL)
		return (0);
	*saved_stdout = dup(STDOUT_FILENO);
	if (*saved_stdout < 0)
	{
		fclose(*stream);
		return (0);
	}
	if (dup2(fileno(*stream), STDOUT_FILENO) < 0)
	{
		close(*saved_stdout);
		fclose(*stream);
		return (0);
	}
	clearerr(stdout);
	return (1);
}

static void	capture_end(FILE *stream, int saved_stdout, t_capture *result)
{
	long	output_size;

	fflush(stdout);
	output_size = ftell(stream);
	if (dup2(saved_stdout, STDOUT_FILENO) < 0)
		result->error = 1;
	close(saved_stdout);
	clearerr(stdout);
	if (output_size < 0 || (size_t)output_size > OUTPUT_CAPACITY)
		result->error = 1;
	else
	{
		rewind(stream);
		result->length = fread(result->output, 1, (size_t)output_size,
				stream);
		if (result->length != (size_t)output_size)
			result->error = 1;
	}
	fclose(stream);
}

#define CAPTURE(result, expression) do { \
	FILE	*capture_stream; \
	int		saved_stdout; \
	memset(&(result), 0, sizeof(result)); \
	if (!capture_begin(&capture_stream, &saved_stdout)) \
		(result).error = 1; \
	else \
	{ \
		(result).return_value = (expression); \
		capture_end(capture_stream, saved_stdout, &(result)); \
	} \
} while (0)

static void	print_escaped(const unsigned char *output, size_t length)
{
	size_t	i;

	i = 0;
	putchar('"');
	while (i < length)
	{
		if (output[i] == '\0')
			printf("\\0");
		else if (output[i] == '\n')
			printf("\\n");
		else if (output[i] == '\t')
			printf("\\t");
		else if (output[i] == '\\' || output[i] == '"')
			printf("\\%c", output[i]);
		else if (output[i] >= 32 && output[i] <= 126)
			putchar(output[i]);
		else
			printf("\\x%02x", output[i]);
		i++;
	}
	putchar('"');
}

static int	captures_match(const t_capture *actual,
		const t_capture *expected)
{
	if (actual->error || expected->error)
		return (0);
	if (actual->return_value != expected->return_value)
		return (0);
	if (actual->length != expected->length)
		return (0);
	return (memcmp(actual->output, expected->output, actual->length) == 0);
}

static void	report_case(const char *name, const t_capture *actual,
		const t_capture *expected)
{
	g_tests_run++;
	if (captures_match(actual, expected))
	{
		g_tests_passed++;
		printf("  %sPASS%s  %s\n", color("\033[32m"), color("\033[0m"),
			name);
		return ;
	}
	printf("  %sFAIL%s  %s\n", color("\033[31m"), color("\033[0m"), name);
	if (actual->error || expected->error)
		printf("        Output capture failed\n");
	printf("        expected: return=%d, bytes=%zu, output=",
		expected->return_value, expected->length);
	print_escaped(expected->output, expected->length);
	printf("\n        actual:   return=%d, bytes=%zu, output=",
		actual->return_value, actual->length);
	print_escaped(actual->output, actual->length);
	putchar('\n');
}

static void	set_expected(t_capture *expected, const char *output,
		int return_value)
{
	memset(expected, 0, sizeof(*expected));
	expected->length = strlen(output);
	memcpy(expected->output, output, expected->length);
	expected->return_value = return_value;
}

#define RUN_CASE(name, ft_expression, printf_expression) do { \
	t_capture	actual; \
	t_capture	expected; \
	CAPTURE(actual, ft_expression); \
	CAPTURE(expected, printf_expression); \
	report_case(name, &actual, &expected); \
} while (0)

#define RUN_EXPECTED(name, ft_expression, text, return_count) do { \
	t_capture	actual; \
	t_capture	expected; \
	CAPTURE(actual, ft_expression); \
	set_expected(&expected, text, return_count); \
	report_case(name, &actual, &expected); \
} while (0)

static void	test_text_and_characters(void)
{
	printf("\n%sText and characters%s\n", color("\033[36m"),
		color("\033[0m"));
	RUN_CASE("empty format", ft_printf(""), printf(""));
	RUN_CASE("literal text", ft_printf("Hello, world!"),
		printf("Hello, world!"));
	RUN_CASE("character", ft_printf("[%c]", 'A'), printf("[%c]", 'A'));
	RUN_CASE("whitespace characters", ft_printf("%c%c", '\n', '\t'),
		printf("%c%c", '\n', '\t'));
	RUN_CASE("embedded NUL character", ft_printf("A%cB", '\0'),
		printf("A%cB", '\0'));
	RUN_CASE("literal percent", ft_printf("100%%"), printf("100%%"));
}

static void	test_strings(void)
{
	printf("\n%sStrings%s\n", color("\033[36m"), color("\033[0m"));
	RUN_CASE("regular string", ft_printf("[%s]", "forty two"),
		printf("[%s]", "forty two"));
	RUN_CASE("empty string", ft_printf("[%s]", ""), printf("[%s]", ""));
	RUN_EXPECTED("NULL string", ft_printf("[%s]", (char *)NULL),
		"[(null)]", 8);
}

static void	test_signed_integers(void)
{
	printf("\n%sSigned integers%s\n", color("\033[36m"),
		color("\033[0m"));
	RUN_CASE("zero", ft_printf("%d", 0), printf("%d", 0));
	RUN_CASE("positive integer", ft_printf("%d", 42), printf("%d", 42));
	RUN_CASE("negative integer", ft_printf("%i", -42), printf("%i", -42));
	RUN_CASE("INT_MAX", ft_printf("%d", INT_MAX), printf("%d", INT_MAX));
	RUN_CASE("INT_MIN", ft_printf("%d", INT_MIN), printf("%d", INT_MIN));
}

static void	test_unsigned_and_hexadecimal(void)
{
	printf("\n%sUnsigned and hexadecimal%s\n", color("\033[36m"),
		color("\033[0m"));
	RUN_CASE("unsigned zero", ft_printf("%u", 0u), printf("%u", 0u));
	RUN_CASE("UINT_MAX", ft_printf("%u", UINT_MAX),
		printf("%u", UINT_MAX));
	RUN_CASE("lowercase hexadecimal", ft_printf("%x", 0xdeadbeefu),
		printf("%x", 0xdeadbeefu));
	RUN_CASE("uppercase hexadecimal", ft_printf("%X", 0xdeadbeefu),
		printf("%X", 0xdeadbeefu));
	RUN_CASE("hexadecimal zero", ft_printf("%x", 0u), printf("%x", 0u));
}

static void	test_pointers(void)
{
	int	value;

	value = 42;
	printf("\n%sPointers%s\n", color("\033[36m"), color("\033[0m"));
	RUN_CASE("valid pointer", ft_printf("%p", (void *)&value),
		printf("%p", (void *)&value));
	RUN_EXPECTED("NULL pointer (snapshot behavior)",
		ft_printf("%p", (void *)NULL), "(nil)", 5);
}

static void	test_combinations(void)
{
	int	value;

	value = 42;
	printf("\n%sCombinations and return counts%s\n", color("\033[36m"),
		color("\033[0m"));
	RUN_CASE("adjacent specifiers", ft_printf("%d%s%x", -7, "abc", 255u),
		printf("%d%s%x", -7, "abc", 255u));
	RUN_CASE("repeated specifiers", ft_printf("%d %d %d", 0, 1, -1),
		printf("%d %d %d", 0, 1, -1));
	RUN_CASE("all conversions",
		ft_printf("%c|%s|%p|%d|%i|%u|%x|%X|%%", 'Q', "test",
			(void *)&value, -42, 42, UINT_MAX, 48879u, 48879u),
		printf("%c|%s|%p|%d|%i|%u|%x|%X|%%", 'Q', "test",
			(void *)&value, -42, 42, UINT_MAX, 48879u, 48879u));
}

int	main(void)
{
	const char	*no_color;

	no_color = getenv("NO_COLOR");
	g_use_color = (no_color == NULL || no_color[0] == '\0');
	printf("%sft_printf test suite%s\n", color("\033[1;36m"),
		color("\033[0m"));
	test_text_and_characters();
	test_strings();
	test_signed_integers();
	test_unsigned_and_hexadecimal();
	test_pointers();
	test_combinations();
	printf("\n%s%d/%d tests passed%s\n", color(g_tests_passed == g_tests_run
			? "\033[1;32m" : "\033[1;31m"), g_tests_passed, g_tests_run,
		color("\033[0m"));
	if (g_tests_passed != g_tests_run)
		return (EXIT_FAILURE);
	return (EXIT_SUCCESS);
}
