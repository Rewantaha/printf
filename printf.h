#ifndef PRINTF_H
#define PRINTF_H

#include <stdarg.h>
#include <stdlib.h>
#include <unistd.h>

/**
 * struct spec - one parsed conversion specification
 * @minus: '-' flag, left justify
 * @plus: '+' flag, always show a sign
 * @space: ' ' flag, space in front of positive numbers
 * @hash: '#' flag, alternative form
 * @zero: '0' flag, pad with zeros
 * @width: minimum field width, 0 when not given
 * @prec: precision, -1 when not given
 * @conv: the conversion character
 */
typedef struct spec
{
	int minus;
	int plus;
	int space;
	int hash;
	int zero;
	int width;
	int prec;
	char conv;
} spec_t;

/* core */
int _printf(const char *format, ...);

/* output primitives */
int _putchar(char c);
int _puts(const char *str);
int put_n(const char *str, int len);
int put_repeat(char c, int count);
int str_len(const char *str);

/* parsing and shared formatting */
const char *parse_spec(const char *p, spec_t *sp, va_list *ap);
int convert_ul(unsigned long value, unsigned int base, int upper, char *out);
int emit_number(const char *body, int body_len, const char *prefix,
		char sign, spec_t *sp);
int emit_string(const char *str, int len, spec_t *sp);

/* conversions */
int print_char(va_list *ap, spec_t *sp);
int print_string(va_list *ap, spec_t *sp);
int print_upper_s(va_list *ap, spec_t *sp);
int print_reverse(va_list *ap, spec_t *sp);
int print_rot13(va_list *ap, spec_t *sp);
int print_int(va_list *ap, spec_t *sp);
int print_unsigned(va_list *ap, spec_t *sp, unsigned int base, int upper);
int print_pointer(va_list *ap, spec_t *sp);
int print_percent(spec_t *sp);

#endif /* PRINTF_H */
