/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mquaibl <mquaibl@learner.42.tech>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-21 09:21:11 by mquaibl           #+#    #+#             */
/*   Updated: 2026-12-21 09:21:11 by mquaibl          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	handle_format(char specifier, va_list *args)
{
	if (specifier == 'd')
		return (ft_putnbr(va_arg(*args, unsigned int)));
	if (specifier == 'c')
		return (ft_putchar(va_arg(*args, int)));
	if (specifier == 's')
		return (ft_putstr(va_arg(*args, char *)));
	if (specifier == '%')
		return (ft_putchar('%'));
	return (-1);
}

static int	parse_format(const char *format, va_list *args)
{
	int	count;
	int	n;

	count = 0;
	while (*format)
	{
		if (*format == '%')
		{
			format++;
			if (!*format)
				return (-1);
			n = handle_format(*format, args);
		}
		else
			n = ft_putchar(*format);
		if (n < 0 || n > INT_MAX - count)
			return (-1);
		count += n;
		format++;
	}
	return (count);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		count;

	if (!format)
		return (-1);
	va_start(args, format);
	count = parse_format(format, &args);
	va_end(args);
	return (count);
}

/* int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		count;
	int		res;
	char	c;
	char	*str;

	count = 0;
	if (!format)
		return (-1);
	va_start(args, format);
	while (*format)
	{
		if (count == INT_MAX)
		{
			va_end(args);
			return (-1);
		}
		if (*format == '%' && *(format + 1) == 'c')
		{
			c = va_arg(args, int);
			if (count == INT_MAX || write(1, &c, 1) != 1)
			{
				va_end(args);
				return (-1);
			}
			count++;
			format += 2;
		}
		else if (*format == '%' && *(format + 1) == 's')
		{
			str = va_arg(args, char *);
			res = print_string(str);
			if (res == -1 || res > INT_MAX - count)
			{
				va_end(args);
				return (-1);
			}
			count += res;
			format += 2;
		}
		else
		{
			if (write(1, format, 1) != 1)
			{
				va_end(args);
				return (-1);
			}
			count++;
			format++;
		}
	}
	va_end(args);
	return (count);
}
 */

#include <stdio.h>

int	main(void)
{
	ft_printf("Hello %c!\n", 'A');
	ft_printf("%s!\n", "I love my school");
	ft_printf("%d\n", 42);
	return (0);
}
