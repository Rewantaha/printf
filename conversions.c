#include "printf.h"

/**
 * print_char - handles %c
 * @ap: argument list
 * @sp: the parsed specification
 *
 * Return: characters printed, -1 on error
 */
int print_char(va_list *ap, spec_t *sp)
{
	char c = (char)va_arg(*ap, int);

	return (emit_string(&c, 1, sp));
}

/**
 * print_string - handles %s
 * @ap: argument list
 * @sp: the parsed specification
 *
 * Return: characters printed, -1 on error
 */
int print_string(va_list *ap, spec_t *sp)
{
	char *str = va_arg(*ap, char *);
	int len;

	if (!str)
		str = "(null)";
	len = str_len(str);
	if (sp->prec >= 0 && sp->prec < len)
		len = sp->prec;
	return (emit_string(str, len, sp));
}

/**
 * print_upper_s - handles %S, non printable characters become \xHH
 * @ap: argument list
 * @sp: the parsed specification
 *
 * Return: characters printed, -1 on error
 */
int print_upper_s(va_list *ap, spec_t *sp)
{
	char *str = va_arg(*ap, char *);
	const char *hex = "0123456789ABCDEF";
	char *out;
	int i, len = 0, total;

	if (!str)
		str = "(null)";
	out = malloc(str_len(str) * 4 + 1);
	if (!out)
		return (-1);
	for (i = 0; str[i] != '\0'; i++)
	{
		unsigned char c = (unsigned char)str[i];

		if (c >= 32 && c < 127)
			out[len++] = (char)c;
		else
		{
			out[len++] = '\\';
			out[len++] = 'x';
			out[len++] = hex[c / 16];
			out[len++] = hex[c % 16];
		}
	}
	out[len] = '\0';
	if (sp->prec >= 0 && sp->prec < len)
		len = sp->prec;
	total = emit_string(out, len, sp);
	free(out);
	return (total);
}

/**
 * print_reverse - handles %r, the string printed backwards
 * @ap: argument list
 * @sp: the parsed specification
 *
 * Return: characters printed, -1 on error
 */
int print_reverse(va_list *ap, spec_t *sp)
{
	char *str = va_arg(*ap, char *);
	char *out;
	int i, len, total;

	if (!str)
		str = "(null)";
	len = str_len(str);
	if (sp->prec >= 0 && sp->prec < len)
		len = sp->prec;
	out = malloc(len + 1);
	if (!out)
		return (-1);
	for (i = 0; i < len; i++)
		out[i] = str[len - 1 - i];
	out[len] = '\0';
	total = emit_string(out, len, sp);
	free(out);
	return (total);
}

/**
 * print_rot13 - handles %R, rot13 of the string
 * @ap: argument list
 * @sp: the parsed specification
 *
 * Return: characters printed, -1 on error
 */
int print_rot13(va_list *ap, spec_t *sp)
{
	char *str = va_arg(*ap, char *);
	char *out;
	int i, len, total;

	if (!str)
		str = "(null)";
	len = str_len(str);
	if (sp->prec >= 0 && sp->prec < len)
		len = sp->prec;
	out = malloc(len + 1);
	if (!out)
		return (-1);
	for (i = 0; i < len; i++)
	{
		char c = str[i];

		if (c >= 'a' && c <= 'z')
			c = (char)('a' + (c - 'a' + 13) % 26);
		else if (c >= 'A' && c <= 'Z')
			c = (char)('A' + (c - 'A' + 13) % 26);
		out[i] = c;
	}
	out[len] = '\0';
	total = emit_string(out, len, sp);
	free(out);
	return (total);
}

/**
 * print_int - handles %d and %i
 * @ap: argument list
 * @sp: the parsed specification
 *
 * Return: characters printed, -1 on error
 */
int print_int(va_list *ap, spec_t *sp)
{
	int value = va_arg(*ap, int);
	unsigned int magnitude;
	char body[40], sign = 0;
	int len;

	if (value < 0)
	{
		magnitude = (unsigned int)(-(value + 1)) + 1u;
		sign = '-';
	}
	else
	{
		magnitude = (unsigned int)value;
		if (sp->plus)
			sign = '+';
		else if (sp->space)
			sign = ' ';
	}
	len = convert_ul((unsigned long)magnitude, 10, 0, body);
	if (sp->prec == 0 && magnitude == 0)
		len = 0;
	return (emit_number(body, len, "", sign, sp));
}

/**
 * print_unsigned - handles %u, %o, %x, %X and %b
 * @ap: argument list
 * @sp: the parsed specification
 * @base: base of the conversion
 * @upper: non zero for upper case digits
 *
 * Return: characters printed, -1 on error
 */
int print_unsigned(va_list *ap, spec_t *sp, unsigned int base, int upper)
{
	unsigned int value = va_arg(*ap, unsigned int);
	char body[40], prefix[3];
	int len;

	prefix[0] = '\0';
	prefix[1] = '\0';
	prefix[2] = '\0';
	len = convert_ul((unsigned long)value, base, upper, body);
	if (sp->hash && value != 0)
	{
		if (base == 16)
		{
			prefix[0] = '0';
			prefix[1] = upper ? 'X' : 'x';
		}
		else if (base == 2)
		{
			prefix[0] = '0';
			prefix[1] = 'b';
		}
	}
	if (sp->prec == 0 && value == 0)
		len = 0;
	if (sp->hash && base == 8)
	{
		if (len == 0)
		{
			body[0] = '0';
			body[1] = '\0';
			len = 1;
		}
		else if (body[0] != '0' && sp->prec <= len)
		{
			prefix[0] = '0';
			prefix[1] = '\0';
		}
	}
	return (emit_number(body, len, prefix, 0, sp));
}

/**
 * print_pointer - handles %p
 * @ap: argument list
 * @sp: the parsed specification
 *
 * Return: characters printed, -1 on error
 */
int print_pointer(va_list *ap, spec_t *sp)
{
	void *ptr = va_arg(*ap, void *);
	char body[40];
	int len;

	if (ptr == NULL)
	{
		spec_t plain = *sp;

		plain.zero = 0;
		return (emit_number("(nil)", 5, "", 0, &plain));
	}
	len = convert_ul((unsigned long)ptr, 16, 0, body);
	return (emit_number(body, len, "0x", 0, sp));
}

/**
 * print_percent - handles %%
 * @sp: the parsed specification
 *
 * Return: characters printed, -1 on error
 */
int print_percent(spec_t *sp)
{
	spec_t plain = *sp;

	plain.zero = 0;
	return (emit_string("%", 1, &plain));
}
