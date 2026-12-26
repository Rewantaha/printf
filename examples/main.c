#include <stdio.h>
#include "../printf.h"

/**
 * main - small demonstration of _printf
 *
 * Return: always 0
 */
int main(void)
{
	_printf("plain text\n");
	_printf("char: %c  string: %s\n", 'A', "hello");
	_printf("signed: %d %i %+d % d\n", 42, -42, 7, 7);
	_printf("unsigned: %u octal: %#o hex: %#x %#X\n", 42u, 8u, 255u, 255u);
	_printf("binary: %b %#b\n", 5u, 5u);
	_printf("width and precision: [%10s] [%-10s] [%.3s] [%08.3d]\n",
		"right", "left", "truncate", -42);
	_printf("pointer: %p  non printable: %S\n", (void *)0x1234, "a\tb");
	_printf("reverse: %r  rot13: %R\n", "stressed", "Hello");
	_printf("literal percent: 100%%\n");
	return (0);
}
