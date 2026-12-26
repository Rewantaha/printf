#include "printf.h"

/**
 * convert_ul - writes an unsigned number in a given base
 * @value: the number
 * @base: base of the conversion, 2 to 16
 * @upper: non zero for upper case digits
 * @out: buffer that receives the digits, NUL terminated
 *
 * Return: number of digits written
 */
int convert_ul(unsigned long value, unsigned int base, int upper, char *out)
{
	const char *digits = upper ? "0123456789ABCDEF" : "0123456789abcdef";
	char tmp[72];
	int len = 0, i;

	do {
		tmp[len++] = digits[value % base];
		value /= base;
	} while (value != 0);
	for (i = 0; i < len; i++)
		out[i] = tmp[len - 1 - i];
	out[len] = '\0';
	return (len);
}

/**
 * emit_number - writes a number body with its sign, prefix and padding
 * @body: the digits, without sign or prefix
 * @body_len: number of digits, may be 0
 * @prefix: "0x", "0X", "0b" or "0", may be empty
 * @sign: '-', '+', ' ' or 0 when there is no sign
 * @sp: the parsed specification
 *
 * Return: characters printed, -1 on error
 */
int emit_number(const char *body, int body_len, const char *prefix,
		char sign, spec_t *sp)
{
	int prefix_len = str_len(prefix);
	int zeros = 0, spaces, total = 0, n;
	int width_used;

	if (sp->prec > body_len)
		zeros = sp->prec - body_len;
	width_used = prefix_len + (sign ? 1 : 0) + zeros + body_len;
	spaces = sp->width - width_used;
	if (spaces < 0)
		spaces = 0;
	if (sp->zero && !sp->minus && sp->prec < 0 && spaces > 0)
	{
		zeros += spaces;
		spaces = 0;
	}
	if (!sp->minus && spaces > 0)
	{
		n = put_repeat(' ', spaces);
		if (n < 0)
			return (-1);
		total += n;
	}
	if (sign)
	{
		n = _putchar(sign);
		if (n < 0)
			return (-1);
		total += n;
	}
	if (prefix_len > 0)
	{
		n = put_n(prefix, prefix_len);
		if (n < 0)
			return (-1);
		total += n;
	}
	if (zeros > 0)
	{
		n = put_repeat('0', zeros);
		if (n < 0)
			return (-1);
		total += n;
	}
	n = put_n(body, body_len);
	if (n < 0)
		return (-1);
	total += n;
	if (sp->minus && spaces > 0)
	{
		n = put_repeat(' ', spaces);
		if (n < 0)
			return (-1);
		total += n;
	}
	return (total);
}

/**
 * emit_string - writes a string with width padding
 * @str: the string
 * @len: how many characters of it to write
 * @sp: the parsed specification
 *
 * Return: characters printed, -1 on error
 */
int emit_string(const char *str, int len, spec_t *sp)
{
	int pad = sp->width - len;
	int total = 0, n;

	if (pad < 0)
		pad = 0;
	if (!sp->minus && pad > 0)
	{
		n = put_repeat(' ', pad);
		if (n < 0)
			return (-1);
		total += n;
	}
	n = put_n(str, len);
	if (n < 0)
		return (-1);
	total += n;
	if (sp->minus && pad > 0)
	{
		n = put_repeat(' ', pad);
		if (n < 0)
			return (-1);
		total += n;
	}
	return (total);
}
