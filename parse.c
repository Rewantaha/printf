#include "printf.h"

/**
 * parse_flags - reads the flag characters
 * @p: position just after '%'
 * @sp: specification being filled
 *
 * Return: first character that is not a flag
 */
static const char *parse_flags(const char *p, spec_t *sp)
{
	for (;; p++)
	{
		if (*p == '-')
			sp->minus = 1;
		else if (*p == '+')
			sp->plus = 1;
		else if (*p == ' ')
			sp->space = 1;
		else if (*p == '#')
			sp->hash = 1;
		else if (*p == '0')
			sp->zero = 1;
		else
			return (p);
	}
}

/**
 * parse_width - reads the field width, including '*'
 * @p: position after the flags
 * @sp: specification being filled
 * @ap: argument list, used by '*'
 *
 * Return: first character after the width
 */
static const char *parse_width(const char *p, spec_t *sp, va_list *ap)
{
	if (*p == '*')
	{
		sp->width = va_arg(*ap, int);
		if (sp->width < 0)
		{
			sp->minus = 1;
			sp->width = -sp->width;
		}
		return (p + 1);
	}
	while (*p >= '0' && *p <= '9')
	{
		sp->width = sp->width * 10 + (*p - '0');
		p++;
	}
	return (p);
}

/**
 * parse_prec - reads the precision, including '*'
 * @p: position after the width
 * @sp: specification being filled
 * @ap: argument list, used by '*'
 *
 * Return: first character after the precision
 */
static const char *parse_prec(const char *p, spec_t *sp, va_list *ap)
{
	if (*p != '.')
		return (p);
	p++;
	sp->prec = 0;
	if (*p == '*')
	{
		sp->prec = va_arg(*ap, int);
		if (sp->prec < 0)
			sp->prec = -1;
		return (p + 1);
	}
	while (*p >= '0' && *p <= '9')
	{
		sp->prec = sp->prec * 10 + (*p - '0');
		p++;
	}
	return (p);
}

/**
 * parse_spec - parses one conversion specification
 * @p: position just after '%'
 * @sp: specification to fill
 * @ap: argument list, used by '*' width and precision
 *
 * Return: pointer to the conversion character, or NULL when the format
 * ends inside a specification or uses an unsupported length modifier
 */
const char *parse_spec(const char *p, spec_t *sp, va_list *ap)
{
	sp->minus = 0;
	sp->plus = 0;
	sp->space = 0;
	sp->hash = 0;
	sp->zero = 0;
	sp->width = 0;
	sp->prec = -1;
	sp->conv = '\0';

	p = parse_flags(p, sp);
	p = parse_width(p, sp, ap);
	p = parse_prec(p, sp, ap);
	if (*p == '\0')
		return (NULL);
	if (*p == 'h' || *p == 'l' || *p == 'L' || *p == 'z' ||
	    *p == 'j' || *p == 't')
		return (NULL);
	sp->conv = *p;
	return (p);
}
