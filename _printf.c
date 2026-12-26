#include "printf.h"

/**
 * dispatch - runs the handler of one conversion
 * @sp: the parsed specification
 * @ap: argument list
 *
 * Return: characters printed, -1 on error
 */
static int dispatch(spec_t *sp, va_list *ap)
{
	switch (sp->conv)
	{
	case 'c':
		return (print_char(ap, sp));
	case 's':
		return (print_string(ap, sp));
	case 'S':
		return (print_upper_s(ap, sp));
	case 'r':
		return (print_reverse(ap, sp));
	case 'R':
		return (print_rot13(ap, sp));
	case 'd':
	case 'i':
		return (print_int(ap, sp));
	case 'u':
		return (print_unsigned(ap, sp, 10, 0));
	case 'o':
		return (print_unsigned(ap, sp, 8, 0));
	case 'x':
		return (print_unsigned(ap, sp, 16, 0));
	case 'X':
		return (print_unsigned(ap, sp, 16, 1));
	case 'b':
		return (print_unsigned(ap, sp, 2, 0));
	case 'p':
		return (print_pointer(ap, sp));
	case '%':
		return (print_percent(sp));
	default:
		break;
	}
	if (_putchar('%') < 0)
		return (-1);
	if (_putchar(sp->conv) < 0)
		return (-1);
	return (2);
}

/**
 * _printf - prints a formatted string to standard output
 * @format: format string
 *
 * Return: number of characters printed, -1 on error or bad format
 */
int _printf(const char *format, ...)
{
	va_list ap;
	const char *p;
	spec_t sp;
	int total = 0, n;

	if (!format)
		return (-1);
	va_start(ap, format);
	for (p = format; *p != '\0'; p++)
	{
		if (*p == '%')
		{
			p = parse_spec(p + 1, &sp, &ap);
			if (p == NULL)
			{
				va_end(ap);
				return (-1);
			}
			n = dispatch(&sp, &ap);
		}
		else
			n = _putchar(*p);
		if (n < 0)
		{
			va_end(ap);
			return (-1);
		}
		total += n;
	}
	va_end(ap);
	return (total);
}
