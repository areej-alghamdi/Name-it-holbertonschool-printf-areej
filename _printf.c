#include "main.h"

/**
 * print_char - prints a single character
 * @args: the argument list
 * Return: 1 (number of characters printed)
 */
int print_char(va_list args)
{
	char c;

	c = va_arg(args, int);
	write(1, &c, 1);
	return (1);
}

/**
 * print_string - prints a full string
 * @args: the argument list
 * Return: number of characters printed
 */
int print_string(va_list args)
{
	char *str;
	int count;

	str = va_arg(args, char *);
	count = 0;

	if (str == NULL)
		str = "(null)";

	while (*str != '\0')
	{
		write(1, str, 1);
		str++;
		count++;
	}
	return (count);
}

/**
 * print_percent - prints a literal percent sign
 * Return: 1 (number of characters printed)
 */
int print_percent(void)
{
	write(1, "%", 1);
	return (1);
}

/**
 * _printf - custom printf function
 * @format: the format string
 * Return: total number of characters printed
 */
int _printf(const char *format, ...)
{
	int i;
	int count;
	va_list args;

	if (format == NULL)
		return (-1);

	i = 0;
	count = 0;
	va_start(args, format);

	while (format[i] != '\0')
	{
		if (format[i] == '%')
		{
			i++;

			if (format[i] == 'c')
				count += print_char(args);

			else if (format[i] == 's')
				count += print_string(args);

			else if (format[i] == '%')
				count += print_percent();

			else
			{
				write(1, "%", 1);
				write(1, &format[i], 1);
				count += 2;
			}
		}
		else
		{
			write(1, &format[i], 1);
			count++;
		}
		i++;
	}

	va_end(args);
	return (count);
}

