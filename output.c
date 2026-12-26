#include "printf.h"

/**
 * _putchar - writes one character to standard output
 * @c: character to write
 *
 * Return: 1 on success, -1 on error
 */
int _putchar(char c)
{
	if (write(1, &c, 1) != 1)
		return (-1);
	return (1);
}

/**
 * str_len - length of a string
 * @str: the string, may be NULL
 *
 * Return: number of characters, 0 for NULL
 */
int str_len(const char *str)
{
	int len = 0;

	if (!str)
		return (0);
	while (str[len] != '\0')
		len++;
	return (len);
}

/**
 * put_n - writes the first len characters of a string
 * @str: the string
 * @len: how many characters to write
 *
 * Return: len on success, -1 on error
 */
int put_n(const char *str, int len)
{
	if (len <= 0)
		return (0);
	if (write(1, str, len) != len)
		return (-1);
	return (len);
}

/**
 * _puts - writes a NUL terminated string
 * @str: the string
 *
 * Return: number of characters written, -1 on error
 */
int _puts(const char *str)
{
	return (put_n(str, str_len(str)));
}

/**
 * put_repeat - writes one character count times
 * @c: the character
 * @count: how many times
 *
 * Return: count on success, -1 on error
 */
int put_repeat(char c, int count)
{
	int i;

	for (i = 0; i < count; i++)
	{
		if (_putchar(c) < 0)
			return (-1);
	}
	return (count);
}
